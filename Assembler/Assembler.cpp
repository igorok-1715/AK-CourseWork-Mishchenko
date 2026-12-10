#include <iostream>
#include "Architecture.h"

using namespace std;
using namespace Architecture;

int main()
{
    cout << "========================================\n";
    cout << "        COMPUTER ARCHITECTURE\n";
    cout << "             COURSE WORK\n";
    cout << "              VARIANT 15\n";
    cout << "        Mishchenko I. V. KI-303\n";
    cout << "              ASSEMBLER\n";
    cout << "========================================\n";

    cout << "Word size: " << WORD_BITS << " bits\n";
    cout << "Memory: " << MEMORY_BYTES << " bytes\n";
    cout << "Memory words: " << MEMORY_WORDS << endl;
    cout << "Registers: " << REGISTER_COUNT << endl;

    return 0;
}
