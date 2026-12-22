struct Format_140A0FFC0
{
    char unk0x00[0x78];
    int nType;                              // 0x78
};

struct Owner_140A0FFC0
{
    char unk0x00[0x90];
    Format_140A0FFC0* pFormat;              // 0x90
};

struct Decoder_140A0FFC0;
typedef int (*Count_140A0FFC0)(Decoder_140A0FFC0* pDecoder);
typedef void (*Emit_140A0FFC0)(Decoder_140A0FFC0* pDecoder, void* pOut, unsigned int nIndex, int nValue);

struct Decoder_140A0FFC0
{
    Owner_140A0FFC0* pOwner;                // 0x000
    char unk0x008[0x18 - 0x08];
    int nError;                             // 0x018
    char unk0x01C[0x28 - 0x1C];
    unsigned int* pStack;                   // 0x028
    int nStack;                             // 0x030
    int nStackSaved;                        // 0x034
    char tOut[0x44 - 0x38];                 // 0x038
    unsigned short nLimit;                  // 0x044
    char unk0x046[0x60 - 0x46];
    const unsigned char* pFlags;            // 0x060
    char unk0x068[0x1D0 - 0x68];
    unsigned short nMode;                   // 0x1D0
    char unk0x1D2[0x1F0 - 0x1D2];
    unsigned short nBase;                   // 0x1F0
    unsigned short nShift;                  // 0x1F2
    char unk0x1F4[0x218 - 0x1F4];
    unsigned char nCode;                    // 0x218
    char unk0x219[0x314 - 0x219];
    bool bCheckMode;                        // 0x314
    bool bStrict;                           // 0x315
    char unk0x316[0x340 - 0x316];
    Emit_140A0FFC0 pfnEmit;                 // 0x340
    char unk0x348[0x350 - 0x348];
    Count_140A0FFC0 pfnCount;               // 0x350
    char unk0x358[0x373 - 0x358];
    bool bFilter;                           // 0x373
    bool bFilterAll;                        // 0x374
    bool bFilterSkip;                       // 0x375
};

// Pops pairs off the decoder's stack, *pCount times: the second of each pair is an index (below the limit), the
// first packs a selector and a value; for entries whose selector matches the decoder's current one, emits the
// index with the value rescaled. A short stack or an index past the limit sets the error when strict.
// 0x0000000140A0FFC0
void sub_0000000140A0FFC0(Decoder_140A0FFC0* pDecoder, const unsigned int* pCount)
{
    const int nTarget = pDecoder->pfnCount(pDecoder);
    const unsigned int nCount = *pCount;
    for (unsigned int i = 1; i <= nCount; i++)
    {
        const int nTop = pDecoder->nStack;
        if (nTop < 2)
        {
            if (pDecoder->bStrict)
                pDecoder->nError = 0x81;
            pDecoder->nStack = 0;
            break;
        }
        const int nNew = nTop - 2;
        pDecoder->nStack = nNew;
        const unsigned short nIndex = (unsigned short)pDecoder->pStack[nTop - 1];
        if (nIndex < pDecoder->nLimit)
        {
            const unsigned int nPacked = pDecoder->pStack[nNew];
            int nSelector = (nPacked >> 4) & 0xF;
            switch (pDecoder->nCode)
            {
            case 0x71: nSelector += 0x10; break;
            case 0x72: nSelector += 0x20; break;
            }
            if (nTarget == pDecoder->nBase + nSelector)
            {
                const int nRaw = nPacked & 0xF;
                const int nValue = (nRaw + (nRaw < 8 ? -8 : -7)) << (6 - pDecoder->nShift);
                if (pDecoder->pOwner->pFormat->nType == 0x28 && pDecoder->bFilter)
                {
                    if (pDecoder->bFilterAll && pDecoder->bFilterSkip)
                        continue;
                    if (!pDecoder->bCheckMode || !pDecoder->nMode)
                    {
                        if (!(pDecoder->pFlags[nIndex] & 0x10))
                            continue;
                    }
                }
                pDecoder->pfnEmit(pDecoder, pDecoder->tOut, nIndex, nValue);
            }
        }
        else if (pDecoder->bStrict)
            pDecoder->nError = 0x86;
    }
    pDecoder->nStackSaved = pDecoder->nStack;
}
