        LW 0 1 mcand
        LW 0 2 mplier
        LW 0 3 one
        LW 0 4 two
        LW 0 5 zero
loop    BEQ 2 5 finish
        AND 2 3 6
        BEQ 6 5 skip
        ADD 0 1 0
skip    ADD 1 1 1
        DIV 2 4 2
        BEQ 5 5 loop
finish  HALT
mcand .fill 32767
mplier .fill 32767
one     .fill 1
two     .fill 2
zero    .fill 0
