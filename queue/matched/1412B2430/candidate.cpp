extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};
// assigns from text and length
void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0
// iblis: differs the tree's name comes from one unit's member operator= (0x140BCACF0); 256 units call it as this plain string assign

long sub_00000001414F3AE8(const char* pString, char** ppEnd, int nBase);   // 0x00000001414F3AE8

typedef void* (*AllocFunc_140B00910)(unsigned long long nSize);
extern AllocFunc_140B00910 gpfn_00000001418A8548;   // 0x00000001418A8548

// The library's own character classes for 7-bit characters.
extern const unsigned char g_00000001415C29E0[];   // 0x00000001415C29E0

inline int IsHexDigit_1412B2430(int c)
{
    if ((c < 0) || (c >= 0x80))
        return 0;
    return g_00000001415C29E0[c] & 0x44;
}

// Decodes %XX escapes in the string in place (a length of 0 means up to the terminator).
// 0x00000001412B2430
void sub_00000001412B2430(String_1400357E0* self)
{
    int nLength = (int)self->nSize;
    if (nLength < 0)
        return;
    unsigned long long nOut = 0;
    unsigned long long nLeft = nLength;
    const char* pIn = self->pData;
    if (!nLength)
        nLeft = strlen(pIn);
    char* pOut = (char*)gpfn_00000001418A8548(nLeft + 1);
    if (!pOut)
        return;
    while (nLeft)
    {
        unsigned char c = *pIn;
        if (c == '%' && nLeft > 2 && IsHexDigit_1412B2430((unsigned char)pIn[1]) && IsHexDigit_1412B2430((unsigned char)pIn[2]))
        {
            char aHex[3];
            char* pEnd;
            aHex[0] = pIn[1];
            aHex[1] = pIn[2];
            aHex[2] = 0;
            c = (unsigned char)sub_00000001414F3AE8(aHex, &pEnd, 16);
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
    sub_00000001400648B0(self, pOut, nSize);
}
