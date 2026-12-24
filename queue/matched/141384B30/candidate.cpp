// 0x0000000141384B30  serializes a message with two optional 64-bit varints (fields 1 and 2) and two optional
// 32-bit varints (fields 3 and 4), then copies its unknown-field bytes.

struct Message_141384B30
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

void sub_00000001409F1D20(void* pTarget, int nValue);   // 0x00000001409F1D20
void sub_00000001409F1F00(void* pTarget, unsigned long long nValue);   // 0x00000001409F1F00
void sub_00000001409F1B30(void* pTarget, void* pData, int nSize);   // 0x00000001409F1B30

// 0x0000000141384B30
void sub_0000000141384B30(Message_141384B30* pThis, void* pOutput)
{
    if ((bool)(pThis->nHasBits & 1))
    {
        const unsigned long long nValue = pThis->nField1;
        sub_00000001409F1D20(pOutput, 8);
        sub_00000001409F1F00(pOutput, nValue);
    }
    if ((bool)((pThis->nHasBits >> 1) & 1))
    {
        const unsigned long long nValue = pThis->nField2;
        sub_00000001409F1D20(pOutput, 0x10);
        sub_00000001409F1F00(pOutput, nValue);
    }
    if ((bool)((pThis->nHasBits >> 2) & 1))
    {
        const int nValue = pThis->nField3;
        sub_00000001409F1D20(pOutput, 0x18);
        sub_00000001409F1D20(pOutput, nValue);
    }
    if ((bool)((pThis->nHasBits >> 3) & 1))
    {
        const int nValue = pThis->nField4;
        sub_00000001409F1D20(pOutput, 0x20);
        sub_00000001409F1D20(pOutput, nValue);
    }
    sub_00000001409F1B30(pOutput, pThis->pUnknownData, pThis->nUnknownSize);
}
