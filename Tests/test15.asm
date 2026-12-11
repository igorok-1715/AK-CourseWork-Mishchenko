        LW 0 1 a
        LW 0 2 b
        JMLE 1 2 jump
        ADD 1 2 3
jump    HALT
a       .fill -5
b       .fill 2
