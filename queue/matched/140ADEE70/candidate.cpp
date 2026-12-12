struct Text_140ADEE70
{
    char pad0[0x8];
    unsigned int nFlags;    // 0x08
    char padC[0x48 - 0xC];
    const char* pData;      // 0x48
    char pad50[0x78 - 0x50];
    int nLength;            // 0x78
    int nOffset;            // 0x7C
};

// 0x0000000140ADEE70
long long sub_0000000140ADEE70(Text_140ADEE70* pText)
{
    if (pText->nLength < 0)
    {
        const char* pEnd = pText->pData + pText->nOffset;
        while (*pEnd)
            ++pEnd;
        int nClamped = (pEnd - pText->pData) < 0x7FFFFFFF ? (int)(pEnd - pText->pData) : 0x7FFFFFFF;
        pText->nFlags &= ~2u;
        pText->nLength = nClamped;
    }
    return pText->nLength;
}
