        LW 0 1 a
        LW 0 2 b
        BEQ 1 2 equal
        ADD 1 2 3
equal   HALT
a       .fill 10
b       .fill 10
