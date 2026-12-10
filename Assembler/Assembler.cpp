#include <iostream>
#include <iomanip>
#include <bitset>
#include "Architecture.h"
#include "Instruction.h"

using namespace std;
using namespace Architecture;

int passed = 0;
int failed = 0;

void Test(
    const char* name,
    EncodedInstruction encoded,
    Opcode opcode,
    int a, int b, int dest,
    int offset, int words,
    Word first, Word second = 0)
{
    DecodedInstruction decoded = Decode(
        encoded.firstWord,
        encoded.secondWord,
        encoded.wordCount
    );

    bool ok =
        decoded.opcode == opcode &&
        decoded.regA == a &&
        decoded.regB == b &&
        decoded.destReg == dest &&
        decoded.offset == offset &&
        decoded.wordCount == words &&
        encoded.wordCount == words &&
        encoded.firstWord == first &&
        encoded.secondWord == second;

    cout << left << setw(20) << name
        << setw(10) << encoded.firstWord
        << setw(10) << encoded.secondWord
        << (ok ? "PASSED" : "FAILED")
        << endl;

    if (ok)
        passed++;
    else
        failed++;
}

int main()
{
    cout << "====================================================\n";
    cout << "              COMPUTER ARCHITECTURE\n";
    cout << "                   COURSE WORK\n";
    cout << "                    VARIANT 15\n";
    cout << "              Mishchenko I. V. KI-303\n";
    cout << "              INSTRUCTION FORMAT TEST\n";
    cout << "====================================================\n\n";

    cout << "Word size: " << WORD_BITS << " bits\n";
    cout << "Memory: " << MEMORY_BYTES << " bytes\n";
    cout << "Memory words: " << MEMORY_WORDS << endl;
    cout << "Registers: " << REGISTER_COUNT << "\n\n";

    cout << left
        << setw(20) << "Instruction"
        << setw(10) << "Word 1"
        << setw(10) << "Word 2"
        << "Result\n";

    cout << "----------------------------------------------------\n";

    // Basic instructions
    Test("ADD 1 2 3",
        EncodeR(Opcode::ADD, 1, 2, 3),
        Opcode::ADD, 1, 2, 3, 0, 1, 332);

    Test("NAND 1 2 3",
        EncodeR(Opcode::NAND, 1, 2, 3),
        Opcode::NAND, 1, 2, 3, 0, 1, 2380);

    Test("LW 0 1 25",
        EncodeI(Opcode::LW, 0, 1, 25),
        Opcode::LW, 0, 1, 0, 25, 2, 4128, 25);

    Test("SW 0 1 30",
        EncodeI(Opcode::SW, 0, 1, 30),
        Opcode::SW, 0, 1, 0, 30, 2, 6176, 30);

    Test("BEQ 1 2 -5",
        EncodeI(Opcode::BEQ, 1, 2, -5),
        Opcode::BEQ, 1, 2, 0, -5, 2, 8512, 65531);

    Test("JALR 1 2",
        EncodeJ(Opcode::JALR, 1, 2),
        Opcode::JALR, 1, 2, 0, 0, 1, 10560);

    Test("HALT",
        EncodeO(Opcode::HALT),
        Opcode::HALT, 0, 0, 0, 0, 1, 12288);

    Test("NOOP",
        EncodeO(Opcode::NOOP),
        Opcode::NOOP, 0, 0, 0, 0, 1, 14336);

    // Arithmetic instructions
    Test("DIV 1 2 3",
        EncodeR(Opcode::DIV, 1, 2, 3),
        Opcode::DIV, 1, 2, 3, 0, 1, 16716);

    Test("XADD 1 2 3",
        EncodeR(Opcode::XADD, 1, 2, 3),
        Opcode::XADD, 1, 2, 3, 0, 1, 18764);

    Test("XIDIV 1 2 3",
        EncodeR(Opcode::XIDIV, 1, 2, 3),
        Opcode::XIDIV, 1, 2, 3, 0, 1, 20812);

    // Logical instructions
    Test("AND 1 2 3",
        EncodeR(Opcode::AND, 1, 2, 3),
        Opcode::AND, 1, 2, 3, 0, 1, 22860);

    Test("XOR 1 2 3",
        EncodeR(Opcode::XOR, 1, 2, 3),
        Opcode::XOR, 1, 2, 3, 0, 1, 24908);

    Test("CMPL 1 2 3",
        EncodeR(Opcode::CMPL, 1, 2, 3),
        Opcode::CMPL, 1, 2, 3, 0, 1, 26956);

    // Control instructions
    Test("JMAE 1 2 10",
        EncodeI(Opcode::JMAE, 1, 2, 10),
        Opcode::JMAE, 1, 2, 0, 10, 2, 28992, 10);

    Test("JMLE 1 2 -5",
        EncodeI(Opcode::JMLE, 1, 2, -5),
        Opcode::JMLE, 1, 2, 0, -5, 2, 31040, 65531);

    // Carry flag instructions
    Test("SBB 1 2 3",
        EncodeR(Opcode::SBB, 1, 2, 3),
        Opcode::SBB, 1, 2, 3, 0, 1, 33100);

    Test("BT 2 3",
        EncodeJ(Opcode::BT, 2, 3),
        Opcode::BT, 2, 3, 0, 0, 1, 35424);

    Test("RCR 1 2 3",
        EncodeR(Opcode::RCR, 1, 2, 3),
        Opcode::RCR, 1, 2, 3, 0, 1, 37196);

    cout << "====================================================\n";
    cout << "Total tests: " << passed + failed << endl;
    cout << "Passed: " << passed << endl;
    cout << "Failed: " << failed << endl;

    cout << "\nFINAL RESULT: "
        << (failed == 0 ? "ALL TESTS PASSED" : "TEST FAILED")
        << endl;

    return failed == 0 ? 0 : 1;
}
