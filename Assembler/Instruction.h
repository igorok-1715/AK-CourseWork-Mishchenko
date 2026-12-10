#pragma once

#include "Architecture.h"
#include <stdexcept>

namespace Architecture
{
    struct EncodedInstruction
    {
        Word firstWord = 0;
        Word secondWord = 0;

        int wordCount = 1;
    };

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

    inline void ValidateRegister(int reg)
    {
        if (reg < 0 || reg >= REGISTER_COUNT)
            throw std::out_of_range("Invalid register");
    }

    inline void ValidateOffset(int offset)
    {
        if (offset < SIGNED_MIN || offset > SIGNED_MAX)
            throw std::out_of_range("Invalid offset");
    }

    inline void ValidateType(
        Opcode opcode,
        InstructionType expectedType)
    {
        if (GetInstructionType(opcode) != expectedType)
            throw std::invalid_argument("Invalid instruction type");
    }

    inline Opcode GetOpcode(Word instruction)
    {
        return static_cast<Opcode>(
            (instruction >> OPCODE_SHIFT) & OPCODE_MASK
            );
    }

    inline int GetRegA(Word instruction)
    {
        return (instruction >> REGA_SHIFT) & REGISTER_MASK;
    }

    inline int GetRegB(Word instruction)
    {
        return (instruction >> REGB_SHIFT) & REGISTER_MASK;
    }

    inline int GetDestReg(Word instruction)
    {
        return (instruction >> DEST_SHIFT) & REGISTER_MASK;
    }

    inline int GetSignedValue(Word value)
    {
        if (value & 0x8000)
            return static_cast<int>(value) - 65536;

        return static_cast<int>(value);
    }

    inline Word EncodeOpcode(Opcode opcode)
    {
        GetInstructionType(opcode);

        return static_cast<Word>(
            static_cast<Word>(opcode) << OPCODE_SHIFT
            );
    }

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
            EncodeOpcode(opcode)
            | (regA << REGA_SHIFT)
            | (regB << REGB_SHIFT)
            | (destReg << DEST_SHIFT)
            );

        return result;
    }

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
            EncodeOpcode(opcode)
            | (regA << REGA_SHIFT)
            | (regB << REGB_SHIFT)
            );

        result.secondWord = static_cast<Word>(offset);
        result.wordCount = 2;

        return result;
    }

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
            EncodeOpcode(opcode)
            | (regA << REGA_SHIFT)
            | (regB << REGB_SHIFT)
            );

        return result;
    }

    inline EncodedInstruction EncodeO(Opcode opcode)
    {
        ValidateType(opcode, InstructionType::O);

        EncodedInstruction result;

        result.firstWord = EncodeOpcode(opcode);

        return result;
    }

    inline EncodedInstruction EncodeB(
        Opcode opcode,
        int regA)
    {
        ValidateType(opcode, InstructionType::B);

        ValidateRegister(regA);

        EncodedInstruction result;

        result.firstWord = static_cast<Word>(
            EncodeOpcode(opcode)
            | (regA << REGA_SHIFT)
            );

        return result;
    }

    inline EncodedInstruction EncodeBR(
        Opcode opcode,
        int regA,
        int offset,
        int destReg)
    {
        ValidateType(opcode, InstructionType::BR);

        ValidateRegister(regA);
        ValidateRegister(destReg);
        ValidateOffset(offset);

        EncodedInstruction result;

        result.firstWord = static_cast<Word>(
            EncodeOpcode(opcode)
            | (regA << REGA_SHIFT)
            | (destReg << REGB_SHIFT)
            );

        result.secondWord = static_cast<Word>(offset);
        result.wordCount = 2;

        return result;
    }

    inline void ValidateReservedBits(
        Word instruction,
        Word mask)
    {
        if ((instruction & mask) != 0)
            throw std::invalid_argument("Invalid reserved bits");
    }

    inline DecodedInstruction Decode(
        Word firstWord,
        Word secondWord,
        int availableWords)
    {
        if (availableWords < 1)
            throw std::invalid_argument("Missing instruction");

        DecodedInstruction result;

        result.opcode = GetOpcode(firstWord);
        result.type = GetInstructionType(result.opcode);
        result.wordCount = GetInstructionWordCount(result.opcode);

        if (availableWords < result.wordCount)
            throw std::invalid_argument("Incomplete instruction");

        switch (result.type)
        {
        case InstructionType::R:
            ValidateReservedBits(firstWord, 0x0003);

            result.regA = GetRegA(firstWord);
            result.regB = GetRegB(firstWord);
            result.destReg = GetDestReg(firstWord);
            break;

        case InstructionType::I:
            ValidateReservedBits(firstWord, 0x001F);

            result.regA = GetRegA(firstWord);
            result.regB = GetRegB(firstWord);
            result.offset = GetSignedValue(secondWord);
            break;

        case InstructionType::J:
            ValidateReservedBits(firstWord, 0x001F);

            result.regA = GetRegA(firstWord);
            result.regB = GetRegB(firstWord);
            break;

        case InstructionType::O:
            ValidateReservedBits(firstWord, 0x07FF);
            break;

        case InstructionType::B:
            ValidateReservedBits(firstWord, 0x00FF);

            result.regA = GetRegA(firstWord);
            break;

        case InstructionType::BR:
            ValidateReservedBits(firstWord, 0x001F);

            result.regA = GetRegA(firstWord);
            result.destReg = GetRegB(firstWord);
            result.offset = GetSignedValue(secondWord);
            break;
        }

        return result;
    }

    inline int GetEffectiveAddress(Word base, int offset)
    {
        int address = static_cast<int>(base) + offset;

        if (address < 0 || address >= MEMORY_WORDS)
            throw std::out_of_range("Memory address out of range");

        return address;
    }
}
