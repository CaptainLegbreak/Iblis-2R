// Writes the message: fields 1 and 2 (32-bit varints) and field 3 (bytes) when present, then the unknown fields.
void sub_00000001409F1D20(void* pTarget, int nValue);   // 0x00000001409F1D20
void sub_0000000140A02D00(int nField, const void* pValue, void* pOutput);   // 0x0000000140A02D00
void sub_00000001409F1B30(void* pTarget, void* pData, int nSize);   // 0x00000001409F1B30

struct Message141424D80
{
    void* pVtbl;              // 0x00
    void* pUnknownData;       // 0x08
    int nUnknownSize;         // 0x10
    char unk0x14[0x1C];
    union { unsigned char nFirstByte; unsigned int nHasBits; };    // 0x30
    char unk0x34[0x04];
    int nFirst;                         // 0x38
    int nSecond;                        // 0x3C
    const void* pThird;                 // 0x40
};

// 0x0000000141395F60
void sub_0000000141395F60(const Message141424D80* pThis, void* pOut)
{
    if (pThis->nFirstByte & 1)
    {
        int nValue = pThis->nFirst;
        sub_00000001409F1D20(pOut, 8);
        sub_00000001409F1D20(pOut, nValue);
    }
    if ((unsigned char)(pThis->nHasBits >> 1) & 1)
    {
        int nValue = pThis->nSecond;
        sub_00000001409F1D20(pOut, 0x10);
        sub_00000001409F1D20(pOut, nValue);
    }
    if ((unsigned char)(pThis->nHasBits >> 2) & 1)
        sub_0000000140A02D00(3, pThis->pThird, pOut);
    sub_00000001409F1B30(pOut, pThis->pUnknownData, pThis->nUnknownSize);
}
