// Writes the message: each entry of repeated field 1, fields 2 and 3 when present, then the unknown fields.
struct String_14074CA20;
void sub_0000000140A7C5C0(int nField, void* pMessage, void* pOutput);   // 0x0000000140A7C5C0
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730
void sub_0000000140A6B840(void* pTarget, void* pData, int nSize);   // 0x0000000140A6B840

struct Message_1413CFAB0
{
    void* pVtbl;                         // 0x00
    void* pUnknownData;                  // 0x08
    int nUnknownSize;                    // 0x10
    char unk0x14[0x30 - 0x14];
    unsigned int nHasBits;               // 0x30
    char unk0x34[0x04];
    void** ppItems;                      // 0x38
    int nItems;                          // 0x40
    char unk0x44[0x50 - 0x44];
    const String_14074CA20* pSecond;     // 0x50
    const String_14074CA20* pThird;      // 0x58
};

// 0x00000001413CFAB0
void sub_00000001413CFAB0(Message_1413CFAB0* pThis, void* pOutput)
{
    for (int i = 0; i < pThis->nItems; ++i)
        sub_0000000140A7C5C0(1, pThis->ppItems[i], pOutput);
    if (pThis->nHasBits & 2)
        sub_0000000140A7C730(2, pThis->pSecond, pOutput);
    if (pThis->nHasBits & 4)
        sub_0000000140A7C730(3, pThis->pThird, pOutput);
    sub_0000000140A6B840(pOutput, pThis->pUnknownData, pThis->nUnknownSize);
}
