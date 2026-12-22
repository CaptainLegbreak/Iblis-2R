extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};
// assigns from text and length
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
// iblis: differs the tree's name comes from one unit's member operator= (0x140C46120); 256 units call it as this plain string assign

long sub_0000000141582208(const char* pString, char** ppEnd, int nBase);   // 0x0000000141582208

typedef void* (*AllocFunc_140B7A880)(unsigned long long nSize);
extern AllocFunc_140B7A880 gpfn_0000000141998558;   // 0x0000000141998558

// The library's own character classes for 7-bit characters.
extern const unsigned char g_00000001416A8950[];   // 0x00000001416A8950

inline int IsHexDigit_141338EE0(int c)
{
    if ((c < 0) || (c >= 0x80))
        return 0;
    return g_00000001416A8950[c] & 0x44;
}

// Decodes %XX escapes in the string in place (a length of 0 means up to the terminator).
// 0x0000000141338EE0
void sub_0000000141338EE0(String_140035890* self)
{
    int nLength = (int)self->nSize;
    if (nLength < 0)
        return;
    unsigned long long nOut = 0;
    unsigned long long nLeft = nLength;
    const char* pIn = self->pData;
    if (!nLength)
        nLeft = strlen(pIn);
    char* pOut = (char*)gpfn_0000000141998558(nLeft + 1);
    if (!pOut)
        return;
    while (nLeft)
    {
        unsigned char c = *pIn;
        if (c == '%' && nLeft > 2 && IsHexDigit_141338EE0((unsigned char)pIn[1]) && IsHexDigit_141338EE0((unsigned char)pIn[2]))
        {
            char aHex[3];
            char* pEnd;
            aHex[0] = pIn[1];
            aHex[1] = pIn[2];
            aHex[2] = 0;
            c = (unsigned char)sub_0000000141582208(aHex, &pEnd, 16);
            pIn += 2;
            nLeft -= 2;
        }
        pOut[nOut] = c;
        ++pIn;
        ++nOut;
        --nLeft;
    }
    pOut[nOut] = 0;
    unsigned long long nSize = *pOut ? strlen(pOut) : 0;
    sub_0000000140069E00(self, pOut, nSize);
}
