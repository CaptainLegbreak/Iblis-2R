void sub_00000001409F1D20(void* pTarget, int nValue);   // 0x00000001409F1D20
void sub_00000001409F1B30(void* pTarget, void* pData, int nSize);   // 0x00000001409F1B30

// Lite message with two uint32 fields (1 and 2); unknown fields kept as raw bytes at +8.
struct Message_14138C600
{
    void* pVtbl;                        // 0x00
    void* pUnknownData;                 // 0x08
    int nUnknownSize;                   // 0x10
    char unk0x14[0x30 - 0x14];
    unsigned int nHasBits;              // 0x30
    char unk0x34[0x04];
    int nFirst;                         // 0x38
    int nSecond;                        // 0x3C
};

// Writes the tag for a varint field, then the value (taken before the tag is written).
inline void WriteUInt32_14138C600(int nField, unsigned int nValue, void* pOutput)
{
    sub_00000001409F1D20(pOutput, nField << 3);
    sub_00000001409F1D20(pOutput, nValue);
}

// 0x000000014138C600
void sub_000000014138C600(Message_14138C600* pThis, void* pOutput)
{
    if (static_cast<bool>(pThis->nHasBits & 1))
        WriteUInt32_14138C600(1, pThis->nFirst, pOutput);
    if (static_cast<bool>((pThis->nHasBits >> 1) & 1))
        WriteUInt32_14138C600(2, pThis->nSecond, pOutput);
    sub_00000001409F1B30(pOutput, pThis->pUnknownData, pThis->nUnknownSize);
}
