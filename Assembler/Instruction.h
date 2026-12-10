#pragma once

#include "Architecture.h"
#include <stdexcept>

namespace Architecture
{
    // Encoded machine instruction
    struct EncodedInstruction
    {
        Word firstWord = 0;
        Word secondWord = 0;

        int wordCount = 1;
    };

    // Decoded machine instruction
    struct DecodedInstruction
    {
        Opcode opcode = Opcode::NOOP;
        InstructionType type = InstructionType::O;

        int regA = 0;
        int regB = 0;
        int destReg = 0;
        int offset = 0;

        int wordCount = 1;
    };

    // Check register number
    inline void ValidateRegister(int reg)
    {
        if (reg < 0 || reg >= REGISTER_COUNT)
        {
            throw std::out_of_range(
                "Invalid register number"
            );
        }
    }

    // Check offset range
    inline void ValidateOffset(int offset)
    {
        if (offset < SIGNED_MIN ||
            offset > SIGNED_MAX)
        {
            throw std::out_of_range(
                "Offset is out of range"
            );
        }
    }

    // Check instruction format
    inline void ValidateType(
        Opcode opcode,
        InstructionType expectedType)
    {
        if (GetInstructionType(opcode) != expectedType)
        {
            throw std::invalid_argument(
                "Invalid instruction format"
            );
        }
    }

    // Get opcode from machine word
    inline Opcode GetOpcode(Word instruction)
    {
        return static_cast<Opcode>(
            (instruction >> OPCODE_SHIFT)
            & OPCODE_MASK
            );
    }

    // Get first register
    inline int GetRegA(Word instruction)
    {
        return (instruction >> REGA_SHIFT)
            & REGISTER_MASK;
    }

    // Get second register
    inline int GetRegB(Word instruction)
    {
        return (instruction >> REGB_SHIFT)
            & REGISTER_MASK;
    }

    // Get destination register
    inline int GetDestReg(Word instruction)
    {
        return (instruction >> DEST_SHIFT)
            & REGISTER_MASK;
    }

    // Convert unsigned word to signed value
    inline int GetSignedValue(Word value)
    {
        if (value & 0x8000)
        {
            return static_cast<int>(value) - 65536;
        }

        return static_cast<int>(value);
    }

    // Encode R-type instruction
    inline EncodedInstruction EncodeR(
        Opcode opcode,
        int regA,
        int regB,
        int destReg)
    {
        ValidateType(opcode, InstructionType::R);

        ValidateRegister(regA);
        ValidateRegister(regB);
        ValidateRegister(destReg);

        EncodedInstruction result;

        result.firstWord = static_cast<Word>(
            (static_cast<Word>(opcode) << OPCODE_SHIFT)
            | (regA << REGA_SHIFT)
            | (regB << REGB_SHIFT)
            | (destReg << DEST_SHIFT)
            );

        result.wordCount = 1;

        return result;
    }

    // Encode I-type instruction
    inline EncodedInstruction EncodeI(
        Opcode opcode,
        int regA,
        int regB,
        int offset)
    {
        ValidateType(opcode, InstructionType::I);

        ValidateRegister(regA);
        ValidateRegister(regB);
        ValidateOffset(offset);

        EncodedInstruction result;

        result.firstWord = static_cast<Word>(
            (static_cast<Word>(opcode) << OPCODE_SHIFT)
            | (regA << REGA_SHIFT)
            | (regB << REGB_SHIFT)
            );

        result.secondWord = static_cast<Word>(offset);

        result.wordCount = 2;

        return result;
    }

    // Encode J-type instruction
    inline EncodedInstruction EncodeJ(
        Opcode opcode,
        int regA,
        int regB)
    {
        ValidateType(opcode, InstructionType::J);

        ValidateRegister(regA);
        ValidateRegister(regB);

        EncodedInstruction result;

        result.firstWord = static_cast<Word>(
            (static_cast<Word>(opcode) << OPCODE_SHIFT)
            | (regA << REGA_SHIFT)
            | (regB << REGB_SHIFT)
            );

        result.wordCount = 1;

        return result;
    }

    // Encode O-type instruction
    inline EncodedInstruction EncodeO(
        Opcode opcode)
    {
        ValidateType(opcode, InstructionType::O);

        EncodedInstruction result;

        result.firstWord = static_cast<Word>(
            static_cast<Word>(opcode) << OPCODE_SHIFT
            );

        result.wordCount = 1;

        return result;
    }

    // Decode machine instruction
    inline DecodedInstruction Decode(
        Word firstWord,
        Word secondWord,
        int availableWords)
    {
        if (availableWords < 1)
        {
            throw std::invalid_argument(
                "Missing instruction word"
            );
        }

        DecodedInstruction result;

        result.opcode = GetOpcode(firstWord);

        result.type = GetInstructionType(
            result.opcode
        );

        switch (result.type)
        {
        case InstructionType::R:

            result.regA = GetRegA(firstWord);
            result.regB = GetRegB(firstWord);
            result.destReg = GetDestReg(firstWord);
            result.wordCount = 1;

            break;

        case InstructionType::I:

            if (availableWords < 2)
            {
                throw std::invalid_argument(
                    "Missing offset word"
                );
            }

            result.regA = GetRegA(firstWord);
            result.regB = GetRegB(firstWord);
            result.offset = GetSignedValue(secondWord);
            result.wordCount = 2;

            break;

        case InstructionType::J:

            result.regA = GetRegA(firstWord);
            result.regB = GetRegB(firstWord);
            result.wordCount = 1;

            break;

        case InstructionType::O:

            result.wordCount = 1;

            break;
        }

        return result;
    }
}
