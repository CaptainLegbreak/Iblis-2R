// Writes the message: fields 1, 2 and 3 when present, then the unknown fields.
struct String_14074CA20;
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730
void sub_0000000140A6B840(void* pTarget, void* pData, int nSize);   // 0x0000000140A6B840

struct Message1413C2E50
{
    void* pVtbl;              // 0x00
    void* pUnknownData;       // 0x08
    int nUnknownSize;         // 0x10
    char unk0x14[0x1C];
    union { unsigned char nFirstByte; unsigned int nHasBits; };    // 0x30
    char unk0x34[0x04];
    const String_14074CA20* pFirst;    // 0x38
    const String_14074CA20* pSecond;   // 0x40
    const String_14074CA20* pThird;    // 0x48
};

// 0x00000001413C2E50
void sub_00000001413C2E50(const Message1413C2E50* pThis, void* pOut)
{
    if (pThis->nFirstByte & 1)
        sub_0000000140A7C730(1, pThis->pFirst, pOut);
    if ((unsigned char)(pThis->nHasBits >> 1) & 1)
        sub_0000000140A7C730(2, pThis->pSecond, pOut);
    if ((unsigned char)(pThis->nHasBits >> 2) & 1)
        sub_0000000140A7C730(3, pThis->pThird, pOut);
    sub_0000000140A6B840(pOut, pThis->pUnknownData, pThis->nUnknownSize);
}
