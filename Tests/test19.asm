        LW 0 1 max
        LW 0 2 one
        ADD 1 2 3
        LW 0 4 smax
        ADD 4 2 5
        LW 0 6 smin
        HALT
max     .fill 65535
one     .fill 1
smax    .fill 32767
smin    .fill -32768
