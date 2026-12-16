void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6B840(void* pTarget, void* pData, int nSize);   // 0x0000000140A6B840

// Lite message with two uint32 fields (1 and 2); unknown fields kept as raw bytes at +8.
struct Message_14141B420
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
inline void WriteUInt32_14141B420(int nField, unsigned int nValue, void* pOutput)
{
    sub_0000000140A6BA30(pOutput, nField << 3);
    sub_0000000140A6BA30(pOutput, nValue);
}

// 0x000000014141B420
void sub_000000014141B420(Message_14141B420* pThis, void* pOutput)
{
    if (static_cast<bool>(pThis->nHasBits & 1))
        WriteUInt32_14141B420(1, pThis->nFirst, pOutput);
    if (static_cast<bool>((pThis->nHasBits >> 1) & 1))
        WriteUInt32_14141B420(2, pThis->nSecond, pOutput);
    sub_0000000140A6B840(pOutput, pThis->pUnknownData, pThis->nUnknownSize);
}
