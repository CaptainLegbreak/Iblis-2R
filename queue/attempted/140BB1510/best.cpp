typedef void* (*AllocFunc_140B7A880)(unsigned long long nSize);
extern AllocFunc_140B7A880 gpfn_0000000141998558;   // 0x0000000141998558
int sub_0000000140B966C0(char* pBuffer, unsigned long long nCapacity, const char* szFormat, ...);   // 0x0000000140B966C0

// Formats [pBegin, pEnd) as "xx:" hex pairs into a new buffer.
// 0x0000000140BB1510
char* sub_0000000140BB1510(const unsigned char* pBegin, const unsigned char* pEnd)
{
    unsigned long long nLength = pEnd - pBegin;
    if (nLength <= 0x5555555555555554ull)
    {
        char* pText = (char*)gpfn_0000000141998558(nLength * 3 + 1);
        if (pText)
        {
            for (const unsigned char* p = pBegin; p < pEnd; ++p)
                sub_0000000140B966C0(pText + (p - pBegin) * 3, 4, "%02x:", *p);
        }
        return pText;
    }
    return 0;
}
