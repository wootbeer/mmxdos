"""Find inputs that play a stage, and write them as an input script for run.py.

    python3 -I rig/autoplay.py -i tests/start_game.txt -o tests/intro.txt -f 20000

From the start script's last frame on, it plays in windows (120 frames). For each window it tries
a few input patterns from the same saved state: run right jumping (three jump timings), dash
jumps, wait, back off left, and turn left firing (the mid-bosses fly in from the left). It
keeps the one that gets X furthest without losing a life, looking a little further on (90
frames of running right) so it doesn't keep a pattern that leaves X falling into a pit. When
none gets X further (the camera is held for a fight), it turns and fires, two windows each
way. It can carry on from a script it wrote: give that as -i.

X's energy is filled when it gets low (a poke in the script: a test aid, so the script reaches
the rest of the game; it isn't playing well). Runs are deterministic, so the script it writes
plays the same with run.py.
"""
import argparse
import os
import sys
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import run                                          # noqa: E402

PLAYER = 0x2AFE67
ENERGY = 0x2AFE7C
WINDOW = 120
LOOKAHEAD = 90


def i32(g, a):
    v = g.u32(a)
    return v - (1 << 32) if v >> 31 else v


def pos(g):
    """X's place in the stage: the camera, then x (the camera can't go back)."""
    return i32(g, 0x29F214) + i32(g, PLAYER + 0x25)


def dead(g):
    return g.u32(PLAYER) == 11 or g.u32(PLAYER) == 1 or g.u32(PLAYER) == 2


def taps(key, start, end, every, hold=6):
    out = []
    for f in range(start, end - hold, every):
        out += [(f, key, True), (f + hold, key, False)]
    return out


def pattern(name, f, n=WINDOW):
    e = f + n
    if name.startswith('run'):                      # run right, jump every p, fire
        p = int(name[3:])
        return ([(f, 'right', True), (e - 1, 'right', False)] + taps('alt', f + 2, e, p, p // 2 + 4)
                + taps('space', f + 1, e, 40))
    if name == 'dash':                              # dash jumps
        out = [(f, 'right', True), (e - 1, 'right', False)]
        for s in range(f + 2, e - 30, 40):
            out += [(s, 'ctrl', True), (s + 4, 'alt', True), (s + 30, 'alt', False),
                    (s + 31, 'ctrl', False)]
        return out
    if name == 'wait':
        return taps('space', f + 1, e, 30)
    if name == 'back':                              # back off left, then wait
        return [(f, 'left', True), (f + 20, 'left', False)] + taps('space', f + 30, e, 30)
    if name in ('fight', 'shoot'):                  # face left (right), fire, jump now and then
        turn = 'left' if name == 'fight' else 'right'
        return ([(f, turn, True), (f + 4, turn, False)] + taps('space', f + 6, e, 12, 4)
                + taps('alt', f + 30, e, 60, 20))
    raise ValueError(name)


NAMES = ['run45', 'run30', 'run60', 'dash', 'wait', 'back', 'fight', 'shoot']


def try_pattern(g, state, f, name):
    g.load(state)
    g.events = sorted(pattern(name, f), key=lambda e: e[0])
    g.advance(f + WINDOW, log=lambda s: None)
    if dead(g):
        return None, None
    after = g.save()
    score = pos(g)
    g.events = sorted(pattern('run45', f + WINDOW, LOOKAHEAD), key=lambda e: e[0])
    g.advance(f + WINDOW + LOOKAHEAD, log=lambda s: None)
    if dead(g):
        return None, None
    return score, after


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('-i', required=True, help='the script to start from (up to the stage)')
    ap.add_argument('-o', required=True, help='the script to write')
    ap.add_argument('-f', type=int, default=20000, help='play to this frame')
    o = ap.parse_args()
    head = open(o.i).read().rstrip('\n') + '\n'
    events = run.read_script(o.i)
    f = max(e[0] for e in events) + 10
    g = run.Game()
    g.begin(events)
    g.advance(f, log=lambda s: None)
    lines = []
    stuck = 0
    t0 = time.time()
    while f < o.f and not g.stopped:
        if g.u16(ENERGY) < 8:                       # a test aid: keep X going
            g.write(ENERGY, (16).to_bytes(2, 'little'))
            lines.append('%d pokew 2AFE7C 10' % f)
        state = g.save()
        before = pos(g)
        best = None
        for name in NAMES:
            score, after = try_pattern(g, state, f, name)
            if score is None:
                continue
            if best is None or score > best[0] + 4:
                best = (score, name, after)
        if best is None:                            # all lose a life: take the first
            best = (None, NAMES[0], None)
        if best[0] is not None and best[0] <= before + 4:     # held: fire both ways in turn
            stuck += 1
            name = ('fight', 'shoot')[stuck // 2 % 2]
            best = (best[0], name if try_pattern(g, state, f, name)[0] is not None else best[1],
                    None)
        else:
            stuck = 0
        name = best[1]
        g.load(state)
        g.events = sorted(pattern(name, f), key=lambda e: e[0])
        for fr, key, down in g.events:
            lines.append('%d %s %s' % (fr, 'down' if down else 'up', key))
        g.advance(f + WINDOW, log=lambda s: None)
        f += WINDOW
        print('frame %5d  %-6s  stage x %5d  X state %2d  energy %2d  (%.0f s)' % (
            f, name, pos(g), g.u32(PLAYER), g.u16(ENERGY), time.time() - t0), flush=True)
        with open(o.o, 'w') as out:
            out.write(head + '# Found by rig/autoplay.py from here on.\n' + '\n'.join(lines) + '\n')


if __name__ == '__main__':
    main()
