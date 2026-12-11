        LW 0 1 a
        LW 0 2 b
        ADD 1 2 3
        DIV 1 2 4
        AND 1 2 5
        XOR 1 2 6
        NAND 1 2 7
        SW 0 3 result
        LW 0 3 result
        BT 1 0
        NOOP
        HALT
a       .fill 15
b       .fill 3
result  .fill 0
