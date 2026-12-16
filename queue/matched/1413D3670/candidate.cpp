// Writes the message: field 1 (a string) and field 2 (a varint, tag 0x10) when present, then the unknown fields.
struct String_14074CA20;
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730
void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6B840(void* pTarget, void* pData, int nSize);   // 0x0000000140A6B840

struct Message1413D3670
{
    void* pVtbl;              // 0x00
    void* pUnknownData;       // 0x08
    int nUnknownSize;         // 0x10
    char unk0x14[0x1C];
    union { unsigned char nFirstByte; unsigned int nHasBits; };    // 0x30
    char unk0x34[0x04];
    const String_14074CA20* pFirst;    // 0x38
    int nSecond;                       // 0x40
};

// 0x00000001413D3670
void sub_00000001413D3670(const Message1413D3670* pThis, void* pOut)
{
    if (pThis->nFirstByte & 1)
        sub_0000000140A7C730(1, pThis->pFirst, pOut);
    if ((unsigned char)(pThis->nHasBits >> 1) & 1)
    {
        int nSecond = pThis->nSecond;
        sub_0000000140A6BA30(pOut, 0x10);
        sub_0000000140A6BA30(pOut, nSecond);
    }
    sub_0000000140A6B840(pOut, pThis->pUnknownData, pThis->nUnknownSize);
}
