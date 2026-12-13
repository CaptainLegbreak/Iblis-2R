// Writes the message: field 1 and field 2 when present, then the unknown fields.
struct String_14074CA20;
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730
void sub_0000000140A7CA10(int nField, const void* pValue, void* pOutput);   // 0x0000000140A7CA10
void sub_0000000140A6B840(void* pTarget, void* pData, int nSize);   // 0x0000000140A6B840

struct Message141410FD0
{
    void* pVtbl;              // 0x00
    void* pUnknownData;       // 0x08
    int nUnknownSize;         // 0x10
    char unk0x14[0x1C];
    union { unsigned char nFirstByte; unsigned int nHasBits; };    // 0x30
    char unk0x34[0x04];
    const String_14074CA20* pFirst;    // 0x38
    const String_14074CA20* pSecond;   // 0x40
};

// 0x0000000141410FD0
void sub_0000000141410FD0(const Message141410FD0* pThis, void* pOut)
{
    if (pThis->nFirstByte & 1)
        sub_0000000140A7C730(1, pThis->pFirst, pOut);
    if ((unsigned char)(pThis->nHasBits >> 1) & 1)
        sub_0000000140A7CA10(2, pThis->pSecond, pOut);
    sub_0000000140A6B840(pOut, pThis->pUnknownData, pThis->nUnknownSize);
}
