/* The VGA, as far as the game uses it: mode 13h, and the unchained 320-wide mode the stages
 * scroll in (four planes, a start address), the palette and the retrace bit. */
#include "machine.h"
#include "state.h"
#include <string.h>

uint8_t vga_dac[768];
int vga_mode = 3;
static uint8_t plane[4][0x10000], linear[0x10000], scratch[0x10000];
static uint32_t seq[8], gc[9], crtc[0x19], seq_i, gc_i, crtc_i, dac_w, dac_r, retrace;
static int chained = 1;

void vga_start(void)
{
    seq[2] = 0xF;
    seq[4] = 0x0E;
}

static void chain(void)
{
    int on = (seq[4] & 8) != 0, p, i;

    if (on == chained)
        return;
    chained = on;
    for (p = 0; p < 4; p++)
        for (i = 0; i < 0x4000; i++)
            if (on)
                linear[i * 4 + p] = plane[p][i];
            else
                plane[p][i] = linear[i * 4 + p];
}

void vga_set_mode(int mode)
{
    vga_mode = mode & 0x7F;
    if (vga_mode == 0x13) {
        vga_start();
        chain();
    }
}

static uint8_t *window(void)
{
    uint32_t m = seq[2] & 0xF;

    if (chained)
        return linear;
    return m == 1 ? plane[0] : m == 2 ? plane[1] : m == 4 ? plane[2] : m == 8 ? plane[3] : scratch;
}

uint32_t vga_read(uint32_t offset, int size)
{
    uint8_t *w = window();
    uint32_t v = 0;
    int i;

    for (i = 0; i < size; i++)
        v |= (uint32_t)w[(offset + i) & 0xFFFF] << (8 * i);
    return v;
}

void vga_write(uint32_t offset, uint32_t value, int size)
{
    uint8_t *w = window();
    int i, p;

    for (i = 0; i < size; i++, value >>= 8) {
        w[(offset + i) & 0xFFFF] = value;
        if (w == scratch)
            for (p = 0; p < 4; p++)
                if (seq[2] & 1 << p)
                    plane[p][(offset + i) & 0xFFFF] = value;
    }
}

uint32_t vga_in(uint32_t port)
{
    switch (port) {
    case 0x3DA: return retrace ^= 9;            /* it alternates, so waits for it end */
    case 0x3C9: return vga_dac[dac_r++ % 768];
    case 0x3C5: return seq[seq_i & 7];
    case 0x3D5: return crtc[crtc_i % 0x19];
    }
    return 0;
}

uint32_t vga_pictures;
void (*vga_shown)(void);

int vga_out(uint32_t port, uint32_t value)
{
    switch (port) {
    case 0x3C4: seq_i = value; break;
    case 0x3C5: seq[seq_i & 7] = value; chain(); break;
    case 0x3CE: gc_i = value; break;
    case 0x3CF: gc[gc_i % 9] = value; break;
    case 0x3D4: crtc_i = value; break;
    case 0x3D5:
        if (crtc_i == 0x0C && crtc[0x0C] != (uint8_t)value) {   /* another page is shown */
            vga_pictures++;
            if (vga_shown)
                vga_shown();
        }
        crtc[crtc_i % 0x19] = value;
        break;
    case 0x3C8: dac_w = value * 3; break;
    case 0x3C7: dac_r = value * 3; break;
    case 0x3C9: vga_dac[dac_w++ % 768] = value & 0x3F; break;
    default: return 0;
    }
    return 1;
}

void vga_indexes(uint8_t out[320 * 200])
{
    uint32_t start = crtc[0x0C] << 8 | crtc[0x0D], x, y;

    if (chained)
        for (x = 0; x < 64000; x++)
            out[x] = linear[(start * 4 + x) & 0xFFFF];
    else
        for (y = 0; y < 200; y++)
            for (x = 0; x < 320; x++)
                out[y * 320 + x] = plane[x & 3][(start + y * 80 + (x >> 2)) & 0xFFFF];
}

void vga_state(state_part *part)
{
#define PART(x) part(&x, sizeof x)
    PART(vga_dac);
    PART(vga_mode);
    PART(plane);
    PART(linear);
    PART(scratch);
    PART(seq);
    PART(gc);
    PART(crtc);
    PART(seq_i);
    PART(gc_i);
    PART(crtc_i);
    PART(dac_w);
    PART(dac_r);
    PART(retrace);
    PART(chained);
}
