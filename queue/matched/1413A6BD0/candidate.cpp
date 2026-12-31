// What a decoder gives for a malformed sequence, by how strict it is: U+FFFD, -1 or, when checked, the length.
static __forceinline int ErrorValue(int nCount, signed char nStrict)
{
    if (nStrict >= 0)
        return nCount;
    else if (nStrict == -3)
        return 0xFFFD;
    else
        return -1;
}

static __forceinline bool IsNonCharacter(int nCode)
{
    return nCode >= 0xFDD0 && (nCode <= 0xFDEF || (nCode & 0xFFFE) == 0xFFFE) && nCode <= 0x10FFFF;
}

// 0x000000014161E900
extern const int g_000000014161E900[];   // smallest code point for each continuation count

// Decodes one UTF-8 sequence whose lead byte has already been read: *pnIndex is the first continuation byte.
// On success stores the index past the sequence and returns the code point; on a bad, overlong, surrogate or
// truncated sequence skips its continuation bytes and returns U+FFFD.
// 0x00000001413A6BD0
int sub_00000001413A6BD0(const unsigned char* pText, int* pnIndex, int nLength, int nCode)
{
    signed char nStrict = -3;   // gives U+FFFD for anything malformed, and lets noncharacters pass
    int i = *pnIndex;
    unsigned char nCount = (unsigned char)nCode < 0xF0 ? ((unsigned char)nCode >= 0xC0) + ((unsigned char)nCode >= 0xE0)
        : (unsigned char)nCode < 0xFE ? 3 + ((unsigned char)nCode >= 0xF8) + ((unsigned char)nCode >= 0xFC) : 0;
    if (i + nCount <= nLength || nLength < 0)
    {
        unsigned char nTrail;

        nCode &= (1 << (6 - nCount)) - 1;
        switch (nCount)
        {
        case 0:
        case 5:
        case 4:
            break;
        case 3:
            nTrail = pText[i++] - 0x80;
            nCode = (nCode << 6) | nTrail;
            if (nCode >= 0x110 || nTrail > 0x3F)
                break;
        case 2:
            nTrail = pText[i++] - 0x80;
            nCode = (nCode << 6) | nTrail;
            if (((nCode & 0xFFE0) == 0x360 && nStrict != -2) || nTrail > 0x3F)
                break;
        case 1:
            nTrail = pText[i++] - 0x80;
            nCode = (nCode << 6) | nTrail;
            if (nTrail > 0x3F)
                break;
            if (nCode >= g_000000014161E900[nCount] && (nStrict <= 0 || !IsNonCharacter(nCode)))
            {
                *pnIndex = i;
                return nCode;
            }
        }
    }
    else
    {
        nCount = (unsigned char)(nLength - i);
    }

    i = *pnIndex;
    while (nCount > 0 && (pText[i] & 0xC0) == 0x80)
    {
        ++i;
        --nCount;
    }
    nCode = ErrorValue(i - *pnIndex, nStrict);
    *pnIndex = i;
    return nCode;
}
