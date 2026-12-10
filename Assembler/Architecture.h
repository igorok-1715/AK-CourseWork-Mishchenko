
#pragma once

#include <cstdint>

namespace Architecture
{
    // Individual variant
    constexpr int VARIANT = 15;

    // Processor parameters
    constexpr int WORD_BITS = 16;
    constexpr int MEMORY_BYTES = 256;
    constexpr int REGISTER_COUNT = 8;

    // Memory organization
    constexpr int WORD_BYTES = WORD_BITS / 8;
    constexpr int MEMORY_WORDS = MEMORY_BYTES / WORD_BYTES;

    // Word limits
    constexpr int UNSIGNED_MAX = 65535;
    constexpr int SIGNED_MIN = -32768;
    constexpr int SIGNED_MAX = 32767;

    // Machine word
    using Word = uint16_t;

    // Machine instruction opcodes
    enum class Opcode : uint16_t
    {
        // Basic instructions
        ADD = 0,
        NAND = 1,
        LW = 2,
        SW = 3,
        BEQ = 4,
        JALR = 5,
        HALT = 6,
        NOOP = 7,

        // Arithmetic instructions (3, 6, 9)
        DIV = 8,
        XADD = 9,
        XIDIV = 10,

        // Logical instructions (1, 2, 15)
        AND = 11,
        XOR = 12,
        CMPL = 13,

        // Control instructions (2, 8)
        JMAE = 14,
        JMLE = 15,

        // Carry flag instructions (2, 3, 7)
        SBB = 16,
        BT = 17,
        RCR = 18
    };

    // Machine instruction formats
    enum class InstructionType
    {
        R,
        I,
        J,
        O
    };

    // Instruction field sizes
    constexpr int OPCODE_BITS = 5;
    constexpr int REGISTER_BITS = 3;

    // Instruction field positions
    constexpr int OPCODE_SHIFT = 11;
    constexpr int REGA_SHIFT = 8;
    constexpr int REGB_SHIFT = 5;
    constexpr int DEST_SHIFT = 2;

    // Bit masks
    constexpr Word OPCODE_MASK = 0x001F;
    constexpr Word REGISTER_MASK = 0x0007;

    // Determine machine instruction format
    inline InstructionType GetInstructionType(Opcode opcode)
    {
        switch (opcode)
        {
            // R-type instructions
        case Opcode::ADD:
        case Opcode::NAND:
        case Opcode::DIV:
        case Opcode::XADD:
        case Opcode::XIDIV:
        case Opcode::AND:
        case Opcode::XOR:
        case Opcode::CMPL:
        case Opcode::SBB:
        case Opcode::RCR:
            return InstructionType::R;

            // I-type instructions
        case Opcode::LW:
        case Opcode::SW:
        case Opcode::BEQ:
        case Opcode::JMAE:
        case Opcode::JMLE:
            return InstructionType::I;

            // J-type instructions
        case Opcode::JALR:
        case Opcode::BT:
            return InstructionType::J;

            // O-type instructions
        case Opcode::HALT:
        case Opcode::NOOP:
            return InstructionType::O;

        default:
            throw "Unknown opcode";
        }
    }

    // Processor state
    struct CPUState
    {
        Word registers[REGISTER_COUNT] = {};
        Word memory[MEMORY_WORDS] = {};

        int PC = 0;
        Word IR = 0;
        Word BR = 0;

        bool CF = false;
        bool halted = false;

        uint64_t instructionCount = 0;
    };
}
