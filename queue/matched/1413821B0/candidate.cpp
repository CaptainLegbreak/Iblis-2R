// Writes the message: field 1 and field 2 when present, then the unknown fields.
struct String_1406DCD20;
void sub_0000000140A02A20(int nField, const String_1406DCD20* pValue, void* pOutput);   // 0x0000000140A02A20
void sub_0000000140A02D00(int nField, const void* pValue, void* pOutput);   // 0x0000000140A02D00
void sub_00000001409F1B30(void* pTarget, void* pData, int nSize);   // 0x00000001409F1B30

struct Message141410FD0
{
    void* pVtbl;              // 0x00
    void* pUnknownData;       // 0x08
    int nUnknownSize;         // 0x10
    char unk0x14[0x1C];
    union { unsigned char nFirstByte; unsigned int nHasBits; };    // 0x30
    char unk0x34[0x04];
    const String_1406DCD20* pFirst;    // 0x38
    const String_1406DCD20* pSecond;   // 0x40
};

// 0x00000001413821B0
void sub_00000001413821B0(const Message141410FD0* pThis, void* pOut)
{
    if (pThis->nFirstByte & 1)
        sub_0000000140A02A20(1, pThis->pFirst, pOut);
    if ((unsigned char)(pThis->nHasBits >> 1) & 1)
        sub_0000000140A02D00(2, pThis->pSecond, pOut);
    sub_00000001409F1B30(pOut, pThis->pUnknownData, pThis->nUnknownSize);
}
