void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
// iblis: differs the same object under the type this unit uses

struct String_1404E0BD0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[16];                       // 0x18

    String_1404E0BD0& operator=(const String_1404E0BD0& tOther)
    {
        if (this != &tOther)
            sub_0000000140069E00(this, tOther.pData, tOther.nSize);
        return *this;
    }
};

struct Object_1404E0BD0
{
    char unk0x000[0x90];
    String_1404E0BD0 t090;                  // 0x090
    char unk0x0B8[0x370];
    String_1404E0BD0 t428;                  // 0x428
    char unk0x450[0x90];
    String_1404E0BD0 t4E0;                  // 0x4E0
    char unk0x508[0x90];
    String_1404E0BD0 t598;                  // 0x598
    char unk0x5C0[0x654];
    unsigned int dwCodes[4];                // 0xC14
    char unk0xC24[0xC];
    unsigned int dwCodeC30;                 // 0xC30
    unsigned int dwCodeC34;                 // 0xC34
    char unk0xC38[0x150];
    String_1404E0BD0 tD88;                  // 0xD88
    String_1404E0BD0 tDB0;                  // 0xDB0
    String_1404E0BD0 tDD8;                  // 0xDD8
    String_1404E0BD0 tE00;                  // 0xE00
    int nWeights[6];                        // 0xE28
};

inline unsigned int GetWeightCode(int nWeight)
{
    unsigned int dwCode = 0;
    switch (nWeight)
    {
    case 1:
        dwCode = ' til';
        break;
    case 2:
        dwCode = ' dem';
        break;
    case 3:
        dwCode = ' yvh';
        break;
    }
    return dwCode;
}

// Takes the stored names over and turns the six weight settings into their item codes.
// 0x00000001404E0BD0
void sub_00000001404E0BD0(Object_1404E0BD0* pThis)
{
    pThis->t090 = pThis->tDD8;
    pThis->t4E0 = pThis->tD88;
    pThis->t428 = pThis->tDB0;
    pThis->t598 = pThis->tE00;
    pThis->dwCodes[0] = GetWeightCode(pThis->nWeights[0]);
    pThis->dwCodes[1] = GetWeightCode(pThis->nWeights[1]);
    pThis->dwCodes[2] = GetWeightCode(pThis->nWeights[2]);
    pThis->dwCodes[3] = GetWeightCode(pThis->nWeights[3]);
    pThis->dwCodeC30 = GetWeightCode(pThis->nWeights[4]);
    pThis->dwCodeC34 = GetWeightCode(pThis->nWeights[5]);
}
