#!/usr/bin/env python3
"""An input script that starts a new game in a stage (0 to 12), then runs right, jumping and firing:
    python3 tests/stage.py 3 > stage3.txt
For the rig (rig/run.py -i) and the port (mmxdos-check -i). The stage select answers the stage."""
import sys

n = int(sys.argv[1])
for i, b in enumerate((0xB8, n, 0, 0, 0, 0xC3)):        # stage_select: mov eax, n; ret
    print('5 poke %X %02X' % (0x134F0 + i, b))
print('''5 poke 29F1C8 1
700 tap space
1000 tap space
1002 every 1 1100 poke 29F1C8 1
1400 down right
1450 every 90 2400 tap alt
1470 every 40 2400 tap space''')
