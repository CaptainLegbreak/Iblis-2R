// Writes the message: field 1 (a 64-bit varint) and field 2 (a 32-bit varint) when present, then the unknown fields.
void sub_00000001409F1D20(void* pTarget, int nValue);   // 0x00000001409F1D20
void sub_00000001409F1F00(void* pTarget, unsigned long long nValue);   // 0x00000001409F1F00
void sub_00000001409F1B30(void* pTarget, void* pData, int nSize);   // 0x00000001409F1B30

struct Message1413BA800
{
    void* pVtbl;              // 0x00
    void* pUnknownData;       // 0x08
    int nUnknownSize;         // 0x10
    char unk0x14[0x1C];
    union { unsigned char nFirstByte; unsigned int nHasBits; };    // 0x30
    char unk0x34[0x04];
    unsigned long long nFirst;          // 0x38
    int nSecond;                        // 0x40
};

// 0x000000014132C470
void sub_000000014132C470(const Message1413BA800* pThis, void* pOut)
{
    if (pThis->nFirstByte & 1)
    {
        unsigned long long nValue = pThis->nFirst;
        sub_00000001409F1D20(pOut, 8);
        sub_00000001409F1F00(pOut, nValue);
    }
    if ((unsigned char)(pThis->nHasBits >> 1) & 1)
    {
        int nValue = pThis->nSecond;
        sub_00000001409F1D20(pOut, 0x10);
        sub_00000001409F1D20(pOut, nValue);
    }
    sub_00000001409F1B30(pOut, pThis->pUnknownData, pThis->nUnknownSize);
}
