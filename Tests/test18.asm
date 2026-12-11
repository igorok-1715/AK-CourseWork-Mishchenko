        LW 0 1 a
        LW 0 2 count
        BT 1 0
        RCR 1 2 3
        HALT
a       .fill 5
count   .fill 1
