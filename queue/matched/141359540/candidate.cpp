void sub_00000001409F1D20(void* pTarget, int nValue);   // 0x00000001409F1D20
void sub_00000001409F1F00(void* pTarget, unsigned long long nValue);   // 0x00000001409F1F00
struct String_1406DCD20;
void sub_0000000140A02A20(int nField, const String_1406DCD20* pValue, void* pOutput);   // 0x0000000140A02A20
void sub_0000000140A02D00(int nField, const void* pValue, void* pOutput);   // 0x0000000140A02D00
void sub_00000001409F1B30(void* pOutput, void* pData, int nSize);   // 0x00000001409F1B30

struct Message_141359540
{
    void* pVtable;                      // 0x00
    void* pUnknownData;                 // 0x08
    int nUnknownSize;                   // 0x10
    char pad14[0x1C];                   // 0x14
    unsigned int nHasBits;              // 0x30
    char pad34[4];                      // 0x34
    unsigned long long nFirst;          // 0x38
    String_1406DCD20* pSecond;          // 0x40
    void* pThird;                       // 0x48

    bool HasBit(int nBit) const { return (nHasBits >> nBit) & 1; }
};

// Writes field 1 (a varint), field 2 (a string), field 3 (a message), then the unknown fields.
// 0x0000000141359540
void sub_0000000141359540(Message_141359540* pMessage, void* pOutput)
{
    if (pMessage->HasBit(0))
    {
        unsigned long long nValue = pMessage->nFirst;
        sub_00000001409F1D20(pOutput, 8);
        sub_00000001409F1F00(pOutput, nValue);
    }
    if (pMessage->HasBit(1))
        sub_0000000140A02A20(2, pMessage->pSecond, pOutput);
    if (pMessage->HasBit(2))
        sub_0000000140A02D00(3, pMessage->pThird, pOutput);
    sub_00000001409F1B30(pOutput, pMessage->pUnknownData, pMessage->nUnknownSize);
}
