/*
    Copyright 2016-2026 melonDS team

    This file is part of melonDS.

    melonDS is free software: you can redistribute it and/or modify it under
    the terms of the GNU General Public License as published by the Free
    Software Foundation, either version 3 of the License, or (at your option)
    any later version.

    melonDS is distributed in the hope that it will be useful, but WITHOUT ANY
    WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
    FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.

    You should have received a copy of the GNU General Public License along
    with melonDS. If not, see http://www.gnu.org/licenses/.
*/

#ifndef MELONDS_UTILS_H
#define MELONDS_UTILS_H

#include <memory>
#include "types.h"
#include <utility>

namespace melonDS
{
/// Ensures that the given array is a power of 2 in length.
///
/// @return If \c len is a power of 2, returns \c data and \c len unchanged
/// without copying anything.
/// If \c data is \c nullptr, returns <tt>{nullptr, 0}</tt>.
/// Otherwise, return a copy of \c data with zero-padding to the next power of 2.
/// @post \c data is \c nullptr, even if it doesn't need to be copied.
/// Frees a \c ROMData: the heap's, or a file mapped by \c MapROM (游典).
struct ROMDeleter
{
    size_t Mapped = 0; ///< bytes to munmap, 0 for memory from new[]
    ROMDeleter() noexcept = default;
    explicit ROMDeleter(size_t mapped) noexcept : Mapped(mapped) {}
    ROMDeleter(const std::default_delete<u8[]>&) noexcept {}
    void operator()(u8* data) const noexcept;
};

/// A cart's ROM. Any std::unique_ptr<u8[]> moves into one.
using ROMData = std::unique_ptr<u8[], ROMDeleter>;

/// Maps \c path (a ROM of exactly \c len bytes) privately, padded with zeros to a power of two as
/// \c PadToPowerOf2 does: nothing is read or copied until the game asks for it, and the system can drop
/// what it has read without swapping it. Writes stay in memory, never in the file.
/// @returns the data and its padded length, or {nullptr, 0} where it can't be mapped.
std::pair<ROMData, u32> MapROM(const char* path, u32 len) noexcept;

std::pair<std::unique_ptr<u8[]>, u32> PadToPowerOf2(std::unique_ptr<u8[]>&& data, u32 len) noexcept;

std::pair<std::unique_ptr<u8[]>, u32> PadToPowerOf2(const u8* data, u32 len) noexcept;

std::unique_ptr<u8[]> CopyToUnique(const u8* data, u32 len) noexcept;

template <typename T>
T GetMSBit(T val)
{
    val |= (val >>  1);
    val |= (val >>  2);
    val |= (val >>  4);

    if constexpr(sizeof(val) > 1) val |= (val >>  8);
    if constexpr(sizeof(val) > 2) val |= (val >> 16);
    if constexpr(sizeof(val) > 4) val |= (val >> 32);
    
    return val - (val >> 1);
}

// convenience function for updating part of a register
template <typename T>
void UpdateRegister(T& reg, T val, T mask)
{
    reg = (reg & ~mask) | (val & mask);
}

}

#endif // MELONDS_UTILS_H
