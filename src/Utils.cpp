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

#include "Utils.h"

#ifndef _WIN32
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#endif

#include <string.h>

namespace melonDS
{
std::pair<std::unique_ptr<u8[]>, u32> PadToPowerOf2(std::unique_ptr<u8[]>&& data, u32 len) noexcept
{
    if (data == nullptr || len == 0)
        return {nullptr, 0};

    if ((len & (len - 1)) == 0)
        return {std::move(data), len};

    u32 newlen = 1;
    while (newlen < len)
        newlen <<= 1;

    auto newdata = std::make_unique<u8[]>(newlen);
    memcpy(newdata.get(), data.get(), len);
    data = nullptr;
    return {std::move(newdata), newlen};
}

std::pair<std::unique_ptr<u8[]>, u32> PadToPowerOf2(const u8* data, u32 len) noexcept
{
    if (len == 0)
        return {nullptr, 0};

    u32 newlen = 1;
    while (newlen < len)
        newlen <<= 1;

    auto newdata = std::make_unique<u8[]>(newlen);
    memcpy(newdata.get(), data, len);
    return {std::move(newdata), newlen};
}

std::unique_ptr<u8[]> CopyToUnique(const u8* data, u32 len) noexcept
{
    if (data == nullptr || len == 0)
        return nullptr;

    auto newdata = std::make_unique<u8[]>(len);
    memcpy(newdata.get(), data, len);
    return newdata;
}

void ROMDeleter::operator()(u8* data) const noexcept
{
#ifndef _WIN32
    if (Mapped)
    {
        munmap(data, Mapped);
        return;
    }
#endif
    delete[] data;
}

std::pair<ROMData, u32> MapROM(const char* path, u32 len) noexcept
{
#ifndef _WIN32
    if (path == nullptr || len == 0 || len > 0x80000000u)
        return {nullptr, 0};

    u32 newlen = 1;
    while (newlen < len)
        newlen <<= 1;

    int fd = open(path, O_RDONLY | O_CLOEXEC);
    if (fd < 0)
        return {nullptr, 0};

    struct stat info {};
    void* base = MAP_FAILED;
    if (fstat(fd, &info) == 0 && info.st_size == (off_t)len)
        base = mmap(nullptr, newlen, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
    if (base != MAP_FAILED && mmap(base, len, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_FIXED, fd, 0) == MAP_FAILED)
    {
        munmap(base, newlen);
        base = MAP_FAILED;
    }
    close(fd);
    if (base == MAP_FAILED)
        return {nullptr, 0};
    return {ROMData(static_cast<u8*>(base), ROMDeleter(newlen)), newlen};
#else
    return {nullptr, 0};
#endif
}
}
