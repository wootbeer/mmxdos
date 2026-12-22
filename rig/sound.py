"""The sound library (Miles AIL 3.02) for the rig: a model of its state, and a log of what the
game asks it to play.

The game gets a digital and a MIDI driver, 8 sample handles and a sequence handle. A sample plays
for its length at its rate, by the rig's instruction clock, and then its end-of-sample callback
runs; a sequence plays for the length of its XMI events (1/120 s ticks) and loops as asked. So
the game sees sounds start and end as it would with a card, and every run is the same.

The log has a line per event: `frame ms what details`. Sounds and songs are named by matching
the data the game loaded against the RAW and XMI files of the game folder. `mix()` makes the
sound effects as a WAV (8-bit, 11025 Hz, mono), from your files: keep it out of the repo.
"""
import os, struct, wave

HANDLES = 0x3B0000          # fake handles, above the game's memory
SMP_FREE, SMP_DONE, SMP_PLAYING, SMP_STOPPED = 1, 2, 4, 8
SEQ_FREE, SEQ_DONE, SEQ_PLAYING, SEQ_STOPPED = 1, 2, 4, 8


def vlq(b, i):
    v = 0
    while True:
        c = b[i]
        i += 1
        v = (v << 7) | (c & 0x7F)
        if not c & 0x80:
            return v, i


def xmi_ticks(data, number=0):
    """The length of sequence `number` of an XMI file, in 120 Hz ticks (the sum of its
    delays)."""
    found = []
    i = 0
    while True:
        i = data.find(b'EVNT', i)
        if i < 0:
            break
        n = struct.unpack('>I', data[i + 4:i + 8])[0]
        found.append(data[i + 8:i + 8 + n])
        i += 8 + n
    if number >= len(found):
        return 0
    b, i, ticks = found[number], 0, 0
    while i < len(b):
        c = b[i]
        if c < 0x80:
            ticks += c
            i += 1
            continue
        i += 1
        hi = c & 0xF0
        if c == 0xFF:
            kind = b[i]
            n, i = vlq(b, i + 1)
            i += n
            if kind == 0x2F:
                break
        elif c in (0xF0, 0xF7):
            n, i = vlq(b, i)
            i += n
        elif hi == 0x90:
            _, i = vlq(b, i + 2)            # key, velocity, then the note's length
        elif hi in (0xC0, 0xD0):
            i += 1
        else:
            i += 2
    return ticks


class Sound:
    def __init__(self, game):
        self.g = game
        self.samples = {}
        self.seq = None
        self.log = []
        self.played = []            # (instruction, data, volume) for mix()
        self.names = {}
        for folder, ext in (('RAW', '.raw'), ('XMI', '.xmi')):
            path = game.find(folder)
            if os.path.isdir(path):
                for f in os.listdir(path):
                    if f.lower().endswith(ext):
                        self.names[open(os.path.join(path, f), 'rb').read()] = f.upper()

    def now(self):
        return self.g.instructions_now()

    def event(self, what, details=''):
        t = self.now()
        ips = self.g.IPS
        self.log.append('%6d %8d %-14s %s' % (t * 60 // ips, t * 1000 // ips, what, details))

    def name_of(self, addr, size):
        data = self.g.read(addr, size)
        for whole, name in self.names.items():
            if whole[:size] == data or whole == data:
                return name
        return '%#x' % addr

    def song_size(self, addr):
        table = self.g.sym('song_table')
        for n in range(8):
            if self.g.u32(table + 8 * n) == addr:
                return n, self.g.u32(table + 8 * n + 4)
        return None, 0

    # times
    def next_due(self):
        due = [s['end'] for s in self.samples.values() if s['state'] == SMP_PLAYING]
        if self.seq and self.seq['state'] == SEQ_PLAYING and self.seq['end'] is not None:
            due.append(self.seq['end'])
        return min(due) if due else None

    def update(self):
        """Ends what has finished by now; returns the callbacks to run (callback, handle)."""
        t = self.now()
        calls = []
        for h, s in self.samples.items():
            if s['state'] == SMP_PLAYING and s['end'] <= t:
                s['state'] = SMP_DONE
                if s['cb']:
                    calls.append((s['cb'], h))
        q = self.seq
        if q and q['state'] == SEQ_PLAYING and q['end'] is not None and q['end'] <= t:
            q['loops_left'] -= 1
            if q['loops_left'] == 0:
                q['state'] = SEQ_DONE
                self.event('song end', q['name'])
            else:
                q['end'] += q['length']
        return calls

    # the AIL calls; arg(n) is the nth argument; the result goes in eax
    def call(self, name, arg):
        g = self.g
        if name in ('AIL_install_DIG_INI', 'AIL_install_MDI_INI'):
            return HANDLES + (0 if 'DIG' in name else 0x10)
        if name == 'AIL_allocate_sample_handle':
            if len(self.samples) >= 8:
                return 0
            h = HANDLES + 0x100 + 0x40 * len(self.samples)
            self.samples[h] = dict(state=SMP_DONE, addr=0, len=0, rate=11025, vol=127,
                                   end=0, cb=0)
            return h
        if name == 'AIL_allocate_sequence_handle':
            self.seq = dict(state=SEQ_DONE, end=None, length=0, loops_left=1, name='', vol=127)
            return HANDLES + 0x1000
        s = self.samples.get(arg(0))
        if name == 'AIL_init_sample':
            s.update(state=SMP_DONE, cb=0, vol=127, rate=11025)
        elif name == 'AIL_set_sample_address':
            s.update(addr=arg(1), len=arg(2))
        elif name == 'AIL_set_sample_playback_rate':
            s['rate'] = arg(1)
        elif name == 'AIL_set_sample_volume':
            s['vol'] = arg(1)
        elif name == 'AIL_register_EOS_callback':
            old = s['cb']
            s['cb'] = arg(1)
            return old
        elif name == 'AIL_start_sample':
            s['state'] = SMP_PLAYING
            s['end'] = self.now() + s['len'] * g.IPS // max(1, s['rate'])
            self.played.append((self.now(), g.read(s['addr'], s['len']), s['vol'], s['rate']))
            self.event('sound', '%-12s handle %d, %d bytes, %d Hz, volume %d' % (
                self.name_of(s['addr'], s['len']), (arg(0) - HANDLES - 0x100) // 0x40, s['len'],
                s['rate'], s['vol']))
        elif name == 'AIL_end_sample':
            if s['state'] == SMP_PLAYING:
                self.event('sound stop', 'handle %d' % ((arg(0) - HANDLES - 0x100) // 0x40))
            s['state'] = SMP_DONE
        elif name == 'AIL_sample_status':
            self.update_now()
            return s['state']
        q = self.seq
        if name == 'AIL_init_sequence':
            n, size = self.song_size(arg(1))
            data = g.read(arg(1), size) if size else b''
            q.update(state=SEQ_DONE, name=self.name_of(arg(1), size) if size else '%#x' % arg(1),
                     length=xmi_ticks(data, arg(2)) * g.IPS // 120, loops_left=1, end=None)
            return 1
        if name == 'AIL_start_sequence':
            q['state'] = SEQ_PLAYING
            q['end'] = self.now() + q['length'] if q['length'] else None
            self.event('song', '%-12s %.1f s' % (q['name'], q['length'] / g.IPS))
        elif name == 'AIL_set_sequence_loop_count':
            q['loops_left'] = arg(1) or 1 << 30
            self.event('song loops', str(arg(1) or 'forever'))
        elif name == 'AIL_set_sequence_volume':
            if q['vol'] != arg(1):
                self.event('song volume', '%d over %d ms' % (arg(1), arg(2)))
            q['vol'] = arg(1)
        elif name == 'AIL_sequence_volume':
            return q['vol']
        elif name == 'AIL_sequence_status':
            self.update_now()
            return q['state'] if q else SEQ_FREE
        elif name == 'AIL_end_sequence':
            if q['state'] in (SEQ_PLAYING, SEQ_STOPPED):
                self.event('song stop', q['name'])
            q['state'] = SEQ_DONE
        elif name == 'AIL_stop_sequence':
            q['state'] = SEQ_STOPPED
            q['left'] = (q['end'] - self.now()) if q['end'] is not None else None
            self.event('song pause', q['name'])
        elif name == 'AIL_resume_sequence':
            if q['state'] == SEQ_STOPPED:
                q['state'] = SEQ_PLAYING
                if q.get('left') is not None:
                    q['end'] = self.now() + q['left']
                self.event('song resume', q['name'])
        return 0

    def update_now(self):
        # a status read between the rig's stops: ends what's due, callbacks wait for the stop
        for cb, h in self.update():
            self.g.pending_callbacks.append((cb, h))

    def mix(self, path, frames):
        rate = 11025
        n = frames * rate // 60
        out = [0] * n
        for t, data, vol, srate in self.played:
            start = t * rate // self.g.IPS
            step = srate / rate
            for i in range(min(int(len(data) / step), n - start)):
                out[start + i] += (data[int(i * step)] - 128) * vol // 127
        w = wave.open(path, 'wb')
        w.setnchannels(1)
        w.setsampwidth(1)
        w.setframerate(rate)
        w.writeframes(bytes(max(0, min(255, v + 128)) for v in out))
        w.close()
