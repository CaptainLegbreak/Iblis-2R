// Writes a UTF-16 text as UTF-8, with a question mark for every code unit that is not part of a valid character.
// The callee's own body, so that the compiler knows which registers it leaves alone.
// 0x00000001411285E0
static __declspec(noinline) bool sub_00000001411285E0(unsigned int nChar, unsigned int nMin, unsigned int nMax)
{
    if (nChar - 0xD800 <= 0x7FF)
        return false;
    return nChar >= nMin && nChar <= nMax;
}
extern const bool g_0000000141E0E92C;   // 0x0000000141E0E92C

// The assertion macro of the text library: a failed test leaves the function.
#define TEXT_CHECK(expr) do { if (!(expr)) return false; } while (g_0000000141E0E92C)

struct TextView_141128880
{
    const unsigned short* pData;            // 0x00
    unsigned long long nSize;               // 0x08
};

// Reads the next character.
inline bool Decode_141128880(const unsigned short* pData, unsigned long long nSize, unsigned long long& nAt, unsigned int& nCharOut)
{
    unsigned int nChar = pData[nAt++];
    if ((nChar & 0xF800) == 0xD800)
    {
        TEXT_CHECK((nChar & 0x400) == 0);
        if (nAt >= nSize)
            return false;
        const unsigned int nNext = pData[nAt];
        if ((nNext & 0xFC00) != 0xDC00)
            return false;
        ++nAt;
        nChar = (nChar << 10) + 0xFCA02400 + nNext;
    }
    TEXT_CHECK(sub_00000001411285E0(nChar, 0, 0x10FFFF));
    nCharOut = nChar;
    return true;
}
// Gives the bytes of a character in one value, the first byte lowest.
inline bool Encode_141128880(unsigned int nChar, unsigned int& nBytes, unsigned int& nCount)
{
    if (nChar == 0)
        return false;
    if (nChar <= 0x7F)
    {
        nBytes = nChar;
        nCount = 1;
    }
    else if (nChar <= 0x7FF)
    {
        nBytes = (0xC0 | (nChar >> 6)) | ((0x80 | (nChar & 0x3F)) << 8);
        nCount = 2;
    }
    else if (nChar <= 0xFFFF)
    {
        nBytes = (0xE0 | (nChar >> 12)) | ((0x80 | ((nChar >> 6) & 0x3F)) << 8) | ((0x80 | (nChar & 0x3F)) << 16);
        nCount = 3;
    }
    else if (nChar <= 0x10FFFF)
    {
        nBytes = (0xF0 | (nChar >> 18)) | ((0x80 | ((nChar >> 12) & 0x3F)) << 8) | ((0x80 | ((nChar >> 6) & 0x3F)) << 16) | ((0x80 | (nChar & 0x3F)) << 24);
        nCount = 4;
    }
    else
        return false;
    return true;
}

inline void Put(char* pOut, unsigned long long* pnOut, char c)
{
    pOut[*pnOut] = c;
    *pnOut += 1;
}
// 0x0000000141128880
bool sub_0000000141128880(const TextView_141128880* pText, char* pOut, unsigned long long* pnOut)
{
    *pnOut = 0;
    for (unsigned long long i = 0; i < pText->nSize;)
    {
        unsigned int nChar;
        unsigned int nBytes;
        unsigned int nCount;
        if (Decode_141128880(pText->pData, pText->nSize, i, nChar) && Encode_141128880(nChar, nBytes, nCount))
        {
            do
            {
                Put(pOut, pnOut, (char)nBytes);
                nBytes >>= 8;
            } while (--nCount);
        }
        else
            Put(pOut, pnOut, '?');
    }
    return true;
}
