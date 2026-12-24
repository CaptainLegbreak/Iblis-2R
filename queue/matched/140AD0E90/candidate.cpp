// 0x0000000140AD0E90  BLTE: read the encoding mode letter of an encoding spec ("n", "z", "c", "e", "b", with an optional ":{...}")
#include <string.h>

struct Result_140AD0FF0
{
    int nLevel;                             // 0x00
    int nBits;                              // 0x04
    bool bMpq;                              // 0x08
    int nType;                              // 0x0C

    Result_140AD0FF0() : nLevel(9), nBits(0xF), bMpq(false), nType(0) {}
};
unsigned char sub_0000000140AD0FF0(const char* pText, const char* pEnd, bool bBraced, Result_140AD0FF0* pSpec);   // 0x0000000140AD0FF0

static inline bool IsSpace_140AD0E90(char c)
{
    return c == ' ' || (unsigned char)(c - 9) <= 4;
}

// 0x0000000140AD0E90
int sub_0000000140AD0E90(const char* pText, const char* pEnd)
{
    if (!pEnd)
        pEnd = pText + strlen(pText);
    bool bColon = false;
    bool bBraced = false;
    for (;;)
    {
        if (pText >= pEnd)
            return 0;
        if (!IsSpace_140AD0E90(*pText))
            break;
        ++pText;
    }
    char cMode = *pText;
    for (++pText; pText < pEnd; ++pText)
    {
        char c = *pText;
        if (IsSpace_140AD0E90(c))
            continue;
        if (c != ':')
            return 0;
        bColon = true;
        for (++pText; pText < pEnd; ++pText)
        {
            char c2 = *pText;
            if (IsSpace_140AD0E90(c2))
                continue;
            if (c2 == '{')
            {
                bBraced = bColon;
                for (++pText;; ++pText)
                {
                    if (pText >= pEnd)
                        return 0;
                    if (!IsSpace_140AD0E90(*pText))
                        break;
                }
            }
            break;
        }
        break;
    }
    int nLower = (unsigned char)(cMode - 'A') <= 25 ? cMode + 0x20 : cMode;
    switch (nLower)
    {
    case 'b':
        return 6;
    case 'c':
        return 4;
    case 'e':
        return 5;
    case 'n':
        return 1;
    case 'z':
        if (bColon)
        {
            Result_140AD0FF0 tSpec;
            sub_0000000140AD0FF0(pText, pEnd, bBraced, &tSpec);
            if (tSpec.nType == 1)
                return 3;
        }
        return 2;
    }
    return 0;
}
