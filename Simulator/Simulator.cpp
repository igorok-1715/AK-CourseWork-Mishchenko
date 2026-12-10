#include <iostream>
#include "../Assembler/Architecture.h"

using namespace std;
using namespace Architecture;

int main()
{
    CPUState cpu;

    cout << "========================================\n";
    cout << "        COMPUTER ARCHITECTURE\n";
    cout << "             COURSE WORK\n";
    cout << "              VARIANT 15\n";
    cout << "        Mishchenko I. V. KI-303\n";
    cout << "              SIMULATOR\n";
    cout << "========================================\n";

    cout << "PC: " << cpu.PC << endl;
    cout << "IR: " << cpu.IR << endl;
    cout << "BR: " << cpu.BR << endl;
    cout << "CF: " << cpu.CF << endl;

    for (int i = 0; i < REGISTER_COUNT; i++)
    {
        cout << "R" << i << ": "
            << cpu.registers[i] << endl;
    }

    return 0;
}