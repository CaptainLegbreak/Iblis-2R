// Writes the message: fields 1 and 2 (32-bit varints) and field 3 (bytes) when present, then the unknown fields.
void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A7CA10(int nField, const void* pValue, void* pOutput);   // 0x0000000140A7CA10
void sub_0000000140A6B840(void* pTarget, void* pData, int nSize);   // 0x0000000140A6B840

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

// 0x0000000141424D80
void sub_0000000141424D80(const Message141424D80* pThis, void* pOut)
{
    if (pThis->nFirstByte & 1)
    {
        int nValue = pThis->nFirst;
        sub_0000000140A6BA30(pOut, 8);
        sub_0000000140A6BA30(pOut, nValue);
    }
    if ((unsigned char)(pThis->nHasBits >> 1) & 1)
    {
        int nValue = pThis->nSecond;
        sub_0000000140A6BA30(pOut, 0x10);
        sub_0000000140A6BA30(pOut, nValue);
    }
    if ((unsigned char)(pThis->nHasBits >> 2) & 1)
        sub_0000000140A7CA10(3, pThis->pThird, pOut);
    sub_0000000140A6B840(pOut, pThis->pUnknownData, pThis->nUnknownSize);
}
