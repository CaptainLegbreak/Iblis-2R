extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)

// Hashes a string by sampling about 32 of its characters: h = h * 37 + c.
// 0x00000001414352E0
unsigned long long sub_00000001414352E0(const char* szText)
{
    unsigned int nHash = 0;
    if (szText)
    {
        int nLength = (int)strlen(szText);
        int nStep = (nLength - 32) / 32 + 1;
        const char* pEnd = szText + nLength;
        for (const char* p = szText; p < pEnd; p += nStep)
            nHash = nHash * 37 + (unsigned char)*p;
    }
    return nHash;
}
