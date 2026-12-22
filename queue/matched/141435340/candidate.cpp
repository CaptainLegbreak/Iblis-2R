// Case-insensitive string hash (h = h * 37 + lower(c)); long strings are sampled with a stride of one character per
// 32 beyond the first 32.
extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

// 0x0000000141435340
unsigned int sub_0000000141435340(const char* pString)
{
    struct { const char* v; } pText = { pString };
    unsigned int& nHash = *(unsigned int*)&pString;
    nHash = 0;
    if (pText.v)
    {
        int nLength = (int)strlen(pText.v);
        int nStep = (nLength - 32) / 32 + 1;
        const char* pEnd = pText.v + nLength;
        for (; pText.v < pEnd; pText.v += nStep)
        {
            unsigned char c = *pText.v;
            if ((unsigned char)(c - 'A') <= 25)
                c += 0x20;
            nHash = nHash * 37 + c;
        }
    }
    return nHash;
}
