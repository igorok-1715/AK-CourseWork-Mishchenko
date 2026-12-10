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
