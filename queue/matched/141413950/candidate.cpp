// 0x0000000141413950  serializes a message with two optional 64-bit varints (fields 1 and 2) and two optional
// 32-bit varints (fields 3 and 4), then copies its unknown-field bytes.

struct Message_141413950
{
    void* pVtbl;                         // 0x00
    void* pUnknownData;                  // 0x08
    int nUnknownSize;                    // 0x10
    char unk0x14[0x1C];
    unsigned int nHasBits;               // 0x30
    char unk0x34[0x04];
    unsigned long long nField1;          // 0x38
    unsigned long long nField2;          // 0x40
    int nField3;                         // 0x48
    int nField4;                         // 0x4C
};

void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6BC10(void* pTarget, unsigned long long nValue);   // 0x0000000140A6BC10
void sub_0000000140A6B840(void* pTarget, void* pData, int nSize);   // 0x0000000140A6B840

// 0x0000000141413950
void sub_0000000141413950(Message_141413950* pThis, void* pOutput)
{
    if ((bool)(pThis->nHasBits & 1))
    {
        const unsigned long long nValue = pThis->nField1;
        sub_0000000140A6BA30(pOutput, 8);
        sub_0000000140A6BC10(pOutput, nValue);
    }
    if ((bool)((pThis->nHasBits >> 1) & 1))
    {
        const unsigned long long nValue = pThis->nField2;
        sub_0000000140A6BA30(pOutput, 0x10);
        sub_0000000140A6BC10(pOutput, nValue);
    }
    if ((bool)((pThis->nHasBits >> 2) & 1))
    {
        const int nValue = pThis->nField3;
        sub_0000000140A6BA30(pOutput, 0x18);
        sub_0000000140A6BA30(pOutput, nValue);
    }
    if ((bool)((pThis->nHasBits >> 3) & 1))
    {
        const int nValue = pThis->nField4;
        sub_0000000140A6BA30(pOutput, 0x20);
        sub_0000000140A6BA30(pOutput, nValue);
    }
    sub_0000000140A6B840(pOutput, pThis->pUnknownData, pThis->nUnknownSize);
}
