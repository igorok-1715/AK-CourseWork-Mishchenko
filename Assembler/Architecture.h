#pragma once

#include <cstdint>
#include <stdexcept>

namespace Architecture
{
    constexpr int VARIANT = 15;

    constexpr int WORD_BITS = 16;
    constexpr int MEMORY_BYTES = 256;
    constexpr int REGISTER_COUNT = 8;

    constexpr int WORD_BYTES = WORD_BITS / 8;
    constexpr int MEMORY_WORDS = MEMORY_BYTES / WORD_BYTES;

    constexpr int UNSIGNED_MAX = 65535;
    constexpr int SIGNED_MIN = -32768;
    constexpr int SIGNED_MAX = 32767;

    using Word = uint16_t;

    enum class Opcode : uint16_t
    {
        ADD = 0,
        NAND = 1,
        LW = 2,
        SW = 3,
        BEQ = 4,
        JALR = 5,
        HALT = 6,
        NOOP = 7,

        DIV = 8,
        XADD = 9,
        XIDIV = 10,

        AND = 11,
        XOR = 12,
        CMPL = 13,

        JMAE = 14,
        JMLE = 15,

        SBB = 16,
        BT = 17,
        RCR = 18,

        SETBR = 19,
        DIV_BR = 20,
        AND_BR = 21,
        XOR_BR = 22
    };

    enum class InstructionType
    {
        R,
        I,
        J,
        O,
        B,
        BR
    };

    constexpr int OPCODE_BITS = 5;
    constexpr int REGISTER_BITS = 3;

    constexpr int OPCODE_SHIFT = 11;
    constexpr int REGA_SHIFT = 8;
    constexpr int REGB_SHIFT = 5;
    constexpr int DEST_SHIFT = 2;

    constexpr Word OPCODE_MASK = 0x001F;
    constexpr Word REGISTER_MASK = 0x0007;

    inline InstructionType GetInstructionType(Opcode opcode)
    {
        switch (opcode)
        {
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

        case Opcode::LW:
        case Opcode::SW:
        case Opcode::BEQ:
        case Opcode::JMAE:
        case Opcode::JMLE:
            return InstructionType::I;

        case Opcode::JALR:
        case Opcode::BT:
            return InstructionType::J;

        case Opcode::HALT:
        case Opcode::NOOP:
            return InstructionType::O;

        case Opcode::SETBR:
            return InstructionType::B;

        case Opcode::DIV_BR:
        case Opcode::AND_BR:
        case Opcode::XOR_BR:
            return InstructionType::BR;

        default:
            throw std::invalid_argument("Unknown opcode");
        }
    }

    inline int GetInstructionWordCount(Opcode opcode)
    {
        InstructionType type = GetInstructionType(opcode);

        if (type == InstructionType::I ||
            type == InstructionType::BR)
        {
            return 2;
        }

        return 1;
    }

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
