
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <stdexcept>

#include "../Assembler/Architecture.h"
#include "../Assembler/Instruction.h"

using namespace std;
using namespace Architecture;

// Protection against infinite loops
constexpr int MAX_INSTRUCTIONS = 100000;

// Load machine code into memory
int LoadMachineCode(
    const string& filename,
    CPUState& cpu)
{
    ifstream input(filename);

    if (!input)
        throw runtime_error("Cannot open machine code file");

    string token;
    int address = 0;

    while (input >> token)
    {
        if (address >= MEMORY_WORDS)
            throw runtime_error("Program exceeds memory");

        size_t position = 0;

        int value = stoi(token, &position, 10);

        if (position != token.size())
            throw runtime_error("Invalid machine word");

        if (value < SIGNED_MIN || value > UNSIGNED_MAX)
            throw runtime_error("Machine word out of range");

        cpu.memory[address] = static_cast<Word>(value);

        address++;
    }

    if (address == 0)
        throw runtime_error("Empty machine code file");

    return address;
}

// Convert opcode to instruction name
string GetInstructionName(Opcode opcode)
{
    switch (opcode)
    {
    case Opcode::ADD: return "ADD";
    case Opcode::NAND: return "NAND";
    case Opcode::LW: return "LW";
    case Opcode::SW: return "SW";
    case Opcode::BEQ: return "BEQ";
    case Opcode::JALR: return "JALR";
    case Opcode::HALT: return "HALT";
    case Opcode::NOOP: return "NOOP";

    case Opcode::DIV: return "DIV";
    case Opcode::XADD: return "XADD";
    case Opcode::XIDIV: return "XIDIV";

    case Opcode::AND: return "AND";
    case Opcode::XOR: return "XOR";
    case Opcode::CMPL: return "CMPL";

    case Opcode::JMAE: return "JMAE";
    case Opcode::JMLE: return "JMLE";

    case Opcode::SBB: return "SBB";
    case Opcode::BT: return "BT";
    case Opcode::RCR: return "RCR";

    case Opcode::SETBR: return "SETBR";
    case Opcode::DIV_BR: return "DIV_BR";
    case Opcode::AND_BR: return "AND_BR";
    case Opcode::XOR_BR: return "XOR_BR";

    default:
        return "UNKNOWN";
    }
}

// Check memory address
void ValidateAddress(int address)
{
    if (address < 0 || address >= MEMORY_WORDS)
        throw out_of_range("Memory address out of range");
}

// Print processor state
void PrintState(
    const CPUState& cpu,
    int loadedWords)
{
    cout << "\n========================================\n";
    cout << "PROCESSOR STATE\n";
    cout << "========================================\n";

    cout << "Instruction count: "
        << cpu.instructionCount << endl;

    cout << "PC: " << cpu.PC << endl;
    cout << "IR: " << cpu.IR << endl;
    cout << "BR: " << cpu.BR << endl;
    cout << "CF: " << cpu.CF << endl;

    cout << "\nREGISTERS\n";

    for (int i = 0; i < REGISTER_COUNT; i++)
    {
        cout << "R" << i << ": "
            << cpu.registers[i]
            << " (signed: "
            << GetSignedValue(cpu.registers[i])
            << ")\n";
    }

    cout << "\nMEMORY\n";

    for (int i = 0; i < loadedWords; i++)
    {
        cout << "Memory[" << setw(3) << i
            << "] = " << cpu.memory[i]
            << endl;
    }
}

// Execute one machine instruction
void ExecuteInstruction(
    CPUState& cpu,
    const DecodedInstruction& instruction)
{
    // Save original operand values
    Word a = cpu.registers[instruction.regA];
    Word b = cpu.registers[instruction.regB];

    int dest = instruction.destReg;
    int offset = instruction.offset;

    // Address of the next instruction
    int nextPC = cpu.PC + instruction.wordCount;

    switch (instruction.opcode)
    {
        // ==============================
        // BASIC INSTRUCTIONS
        // ==============================

    case Opcode::ADD:
    {
        cpu.registers[dest] =
            static_cast<Word>(a + b);

        break;
    }

    case Opcode::NAND:
    {
        cpu.registers[dest] =
            static_cast<Word>(~(a & b));

        break;
    }

    case Opcode::LW:
    {
        int address =
            GetEffectiveAddress(a, offset);

        cpu.registers[instruction.regB] =
            cpu.memory[address];

        break;
    }

    case Opcode::SW:
    {
        int address =
            GetEffectiveAddress(a, offset);

        cpu.memory[address] = b;

        break;
    }

    case Opcode::BEQ:
    {
        if (a == b)
            nextPC += offset;

        break;
    }

    case Opcode::JALR:
    {
        cpu.registers[instruction.regB] =
            static_cast<Word>(nextPC);

        nextPC =
            cpu.registers[instruction.regA];

        break;
    }

    case Opcode::HALT:
    {
        cpu.halted = true;

        break;
    }

    case Opcode::NOOP:
    {
        break;
    }

    // ==============================
    // ARITHMETIC INSTRUCTIONS
    // ==============================

    case Opcode::DIV:
    {
        if (b == 0)
            throw runtime_error("Division by zero");

        cpu.registers[dest] =
            static_cast<Word>(a / b);

        break;
    }

    case Opcode::XADD:
    {
        Word result =
            static_cast<Word>(a + b);

        cpu.registers[instruction.regA] = b;
        cpu.registers[instruction.regB] = a;

        cpu.registers[dest] = result;

        break;
    }

    case Opcode::XIDIV:
    {
        int signedA = GetSignedValue(a);
        int signedB = GetSignedValue(b);

        if (signedB == 0)
            throw runtime_error("Division by zero");

        int result = signedA / signedB;

        if (result < SIGNED_MIN ||
            result > SIGNED_MAX)
        {
            throw runtime_error(
                "Signed division overflow"
            );
        }

        cpu.registers[instruction.regA] = b;
        cpu.registers[instruction.regB] = a;

        cpu.registers[dest] =
            static_cast<Word>(result);

        break;
    }

    // ==============================
    // LOGICAL INSTRUCTIONS
    // ==============================

    case Opcode::AND:
    {
        cpu.registers[dest] = a & b;

        break;
    }

    case Opcode::XOR:
    {
        cpu.registers[dest] = a ^ b;

        break;
    }

    case Opcode::CMPL:
    {
        cpu.registers[dest] =
            (a < b) ? 1 : 0;

        break;
    }

    // ==============================
    // CONTROL INSTRUCTIONS
    // ==============================

    case Opcode::JMAE:
    {
        if (a >= b)
            nextPC += offset;

        break;
    }

    case Opcode::JMLE:
    {
        if (GetSignedValue(a) <=
            GetSignedValue(b))
        {
            nextPC += offset;
        }

        break;
    }

    // ==============================
    // CARRY FLAG INSTRUCTIONS
    // ==============================

    case Opcode::SBB:
    {
        int carry = cpu.CF ? 1 : 0;

        int result =
            static_cast<int>(a)
            - static_cast<int>(b)
            - carry;

        cpu.CF = (result < 0);

        cpu.registers[dest] =
            static_cast<Word>(result);

        break;
    }

    case Opcode::BT:
    {
        int bit = static_cast<int>(b);

        if (bit >= WORD_BITS)
            throw out_of_range(
                "Invalid bit position"
            );

        cpu.CF =
            ((a >> bit) & 1) != 0;

        break;
    }

    case Opcode::RCR:
    {
        Word result = a;

        int count =
            b % (WORD_BITS + 1);

        for (int i = 0; i < count; i++)
        {
            bool oldCarry = cpu.CF;

            cpu.CF =
                (result & 1) != 0;

            result =
                static_cast<Word>(result >> 1);

            if (oldCarry)
                result |= 0x8000;
        }

        cpu.registers[dest] = result;

        break;
    }

    // ==============================
    // BR-RELATIVE ADDRESSING
    // ==============================

    case Opcode::SETBR:
    {
        cpu.BR = a;

        break;
    }

    case Opcode::DIV_BR:
    {
        int address =
            GetEffectiveAddress(cpu.BR, offset);

        Word operand = cpu.memory[address];

        if (operand == 0)
            throw runtime_error("Division by zero");

        cpu.registers[dest] =
            static_cast<Word>(a / operand);

        break;
    }

    case Opcode::AND_BR:
    {
        int address =
            GetEffectiveAddress(cpu.BR, offset);

        cpu.registers[dest] =
            a & cpu.memory[address];

        break;
    }

    case Opcode::XOR_BR:
    {
        int address =
            GetEffectiveAddress(cpu.BR, offset);

        cpu.registers[dest] =
            a ^ cpu.memory[address];

        break;
    }

    default:
    {
        throw runtime_error("Unknown instruction");
    }
    }

    // Keep register R0 permanently equal to zero
    cpu.registers[0] = 0;

    // Update processor state
    cpu.PC = nextPC;
    cpu.instructionCount++;
}

// Fetch and decode instruction
DecodedInstruction FetchInstruction(
    CPUState& cpu,
    int loadedWords)
{
    ValidateAddress(cpu.PC);

    if (cpu.PC >= loadedWords)
    {
        throw out_of_range(
            "Instruction address outside loaded program"
        );
    }

    cpu.IR = cpu.memory[cpu.PC];

    int availableWords = loadedWords - cpu.PC;

    Word secondWord = 0;

    if (availableWords >= 2)
    {
        secondWord = cpu.memory[cpu.PC + 1];
    }

    return Decode(
        cpu.IR,
        secondWord,
        availableWords
    );
}

// Run processor simulation
void RunSimulator(
    CPUState& cpu,
    int loadedWords,
    bool trace)
{
    while (!cpu.halted)
    {
        if (cpu.instructionCount >= MAX_INSTRUCTIONS)
        {
            throw runtime_error(
                "Instruction limit exceeded"
            );
        }

        DecodedInstruction instruction =
            FetchInstruction(cpu, loadedWords);

        if (trace)
        {
            PrintState(cpu, loadedWords);

            cout << "\nEXECUTING: "
                << GetInstructionName(
                    instruction.opcode
                )
                << endl;
        }

        ExecuteInstruction(cpu, instruction);
    }
}

// Main program
int main(int argc, char* argv[])
{
    CPUState cpu;

    cout << "====================================================\n";
    cout << "              COMPUTER ARCHITECTURE\n";
    cout << "                   COURSE WORK\n";
    cout << "                    VARIANT 15\n";
    cout << "              Mishchenko I. V. KI-303\n";
    cout << "                PROCESSOR SIMULATOR\n";
    cout << "====================================================\n";

    string filename;

    bool trace = true;

    if (argc == 2)
    {
        filename = argv[1];
    }
    else if (argc == 1)
    {
        cout << "\nMachine code file: ";
        getline(cin, filename);

        cout << "\nSelect simulation mode:\n";
        cout << "1. Full trace\n";
        cout << "2. Final state only\n";
        cout << "Your choice: ";

        int choice;

        if (!(cin >> choice) ||
            (choice != 1 && choice != 2))
        {
            cerr << "Invalid simulation mode\n";

            return 1;
        }

        trace = (choice == 1);
    }
    else
    {
        cerr << "Usage: Simulator program.mc\n";

        return 1;
    }

    try
    {
        int loadedWords =
            LoadMachineCode(filename, cpu);

        cout << "\nPROGRAM LOADED SUCCESSFULLY\n";

        cout << "Machine words: "
            << loadedWords << endl;

        cout << "Memory used: "
            << loadedWords * WORD_BYTES
            << " bytes\n";

        RunSimulator(cpu, loadedWords, trace);

        cout << "\n========================================\n";
        cout << "MACHINE HALTED\n";
        cout << "========================================\n";

        cout << "Total instructions executed: "
            << cpu.instructionCount << endl;

        cout << "\nFINAL PROCESSOR STATE\n";

        PrintState(cpu, loadedWords);

        cout << "\nSIMULATION COMPLETED SUCCESSFULLY\n";

        return 0;
    }
    catch (const exception& error)
    {
        cerr << "\nSIMULATION ERROR: "
            << error.what() << endl;

        cerr << "PC: " << cpu.PC << endl;

        cerr << "Executed instructions: "
            << cpu.instructionCount << endl;

        return 1;
    }
}
