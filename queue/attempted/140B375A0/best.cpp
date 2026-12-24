typedef void* (*AllocFunc_140B00910)(unsigned long long nSize);
extern AllocFunc_140B00910 gpfn_00000001418A8548;   // 0x00000001418A8548
int sub_0000000140B1C750(char* pBuffer, unsigned long long nCapacity, const char* szFormat, ...);   // 0x0000000140B1C750

// Formats [pBegin, pEnd) as "xx:" hex pairs into a new buffer.
// 0x0000000140B375A0
char* sub_0000000140B375A0(const unsigned char* pBegin, const unsigned char* pEnd)
{
    unsigned long long nLength = pEnd - pBegin;
    if (nLength <= 0x5555555555555554ull)
    {
        char* pText = (char*)gpfn_00000001418A8548(nLength * 3 + 1);
        if (pText)
        {
            for (const unsigned char* p = pBegin; p < pEnd; ++p)
                sub_0000000140B1C750(pText + (p - pBegin) * 3, 4, "%02x:", *p);
        }
        return pText;
    }
    return 0;
}
