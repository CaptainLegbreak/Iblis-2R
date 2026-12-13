struct Key_140B0E630
{
    void* p00;                              // 0x00
    int nLength;                            // 0x08
    unsigned int nHash0C;                   // 0x0C
    unsigned int nHash10;                   // 0x10
    unsigned int nHash14;                   // 0x14
    const unsigned short* pText;            // 0x18
};

// Hashes the text (sampling at most about 32 characters) and mixes in the three stored values.
// 0x0000000140B0E630
unsigned int sub_0000000140B0E630(Key_140B0E630* pKey)
{
    unsigned int nHash = 0;
    const unsigned short* pText = pKey->pText;
    if (pText)
    {
        int nLength = pKey->nLength;
        int nStep = (nLength - 32) / 32 + 1;
        const unsigned short* pEnd = pText + nLength;
        for (; pText < pEnd; pText += nStep)
        {
            nHash = nHash * 37 + *pText;
        }
    }

    return pKey->nHash14 ^ pKey->nHash10 ^ pKey->nHash0C ^ nHash;
}
