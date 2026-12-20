inline bool IsSurrogate_140BC9E40(unsigned short nUnit)
{
    return (nUnit & 0xF800) == 0xD800;
}

inline bool IsValidCodePoint_140BC9E40(unsigned nCode)
{
    if (nCode >= 0x110000)
        return false;
    if (nCode < 0x10000 && IsSurrogate_140BC9E40(static_cast<unsigned short>(nCode)))
        return false;
    if ((nCode & 0xFFFE) == 0xFFFE)
        return false;
    if (nCode - 0xFDD0 <= 0x1F)
        return false;
    return true;
}

// Writes one UTF-16 unit for a code point; a supplementary code point keeps its low surrogate in the state.
// Returns 0 when done, 2 when a low surrogate is pending, 3 for an invalid code point.
// 0x0000000140BC9E40
int sub_0000000140BC9E40(unsigned nCode, unsigned short* pOut, unsigned* pState)
{
    unsigned nState = *pState;
    if ((nState & 0x3000000) == 0)
    {
        if (!IsValidCodePoint_140BC9E40(nCode))
            return 3;
        unsigned short nUnit = static_cast<unsigned short>(nCode);
        if (nCode < 0x10000)
        {
            if (IsSurrogate_140BC9E40(nUnit))
                return 3;
            *pOut = nUnit;
            return 0;
        }
        nState = (nCode & 0xFFFFFF) | (nState & 0xDD000000) | 0x11000000;
        *pState = nState;
        *pOut = static_cast<unsigned short>(((static_cast<unsigned short>((nState >> 16) - 1) | 0xFF60) << 6) | ((nState >> 10) & 0x3F));
        return 2;
    }
    nState &= 0xCCFFFFFF;
    *pState = nState;
    *pOut = static_cast<unsigned short>((nState & 0x3FF) | 0xDC00);
    return 0;
}
