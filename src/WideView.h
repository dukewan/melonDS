/*
    Copyright 2016-2025 melonDS team
    Copyright 2026 WideMelon contributors (github.com/pruefsumme/widemelon)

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

#ifndef WIDEVIEW_H
#define WIDEVIEW_H

#include "types.h"

/// The 3D seen wider than the DS's 256 pixels (游典: 上屏 3D 宽屏), as WideMelon does it, for the
/// HybridRenderer: clip-space X squeezed so the DS's own view covers the middle 256 of Width pixels, what it
/// clipped at the sides lands beside it, and the 3D is drawn stretched back over a target Width wide.
namespace melonDS::WideView
{

constexpr int NativeWidth = 256;
constexpr int MaxWidth = 768;

/// An even number in 256..768, else the DS's own.
constexpr int Sanitize(int width) noexcept
{
    return (width < NativeWidth || width > MaxWidth || (width & 1)) ? NativeWidth : width;
}

constexpr s32 ProjectX(s32 x, int width) noexcept
{
    return (s32)(((s64)x * NativeWidth) / width);
}

}

#endif // WIDEVIEW_H
