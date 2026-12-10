        LW 0 1 num1
        LW 0 2 num2
        ADD 1 2 3
        DIV 1 2 4
        AND 1 2 5
        XOR 1 2 6
        LW 0 7 base
        SETBR 7
        DIV_BR 1 0 4
        AND_BR 1 0 5
        XOR_BR 1 0 6
        HALT
num1    .fill 20
num2    .fill 4
base    .fill num2
