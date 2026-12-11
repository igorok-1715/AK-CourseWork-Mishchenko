        LW 0 1 a
        LW 0 2 b
        JMAE 1 2 jump
        ADD 1 2 3
jump    HALT
a       .fill 65535
b       .fill 1
