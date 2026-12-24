void sub_00000001409F1D20(void* pTarget, int nValue);   // 0x00000001409F1D20
void sub_00000001409F1B30(void* pTarget, void* pData, int nSize);   // 0x00000001409F1B30

struct Message_1413814C0
{
    void* pVtbl;                         // 0x00
    char* pUnknownData;                  // 0x08
    int nUnknownSize;                    // 0x10
    char pad14[0x30 - 0x14];
    unsigned int nHasBits;               // 0x30
    char pad34[0x38 - 0x34];
    int nFirst;                          // 0x38
    int nSecond;                         // 0x3C
    int nThird;                          // 0x40

    bool HasBit(int nBit) const { return (nHasBits >> nBit) & 1; }
};

// Writes fields 1 to 3 (varints) when present, then the unknown fields' raw bytes.
// 0x00000001413814C0
void sub_00000001413814C0(Message_1413814C0* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
    {
        int nValue = pThis->nFirst;
        sub_00000001409F1D20(pOutput, 8);
        sub_00000001409F1D20(pOutput, nValue);
    }
    if (pThis->HasBit(1))
    {
        int nValue = pThis->nSecond;
        sub_00000001409F1D20(pOutput, 0x10);
        sub_00000001409F1D20(pOutput, nValue);
    }
    if (pThis->HasBit(2))
    {
        int nValue = pThis->nThird;
        sub_00000001409F1D20(pOutput, 0x18);
        sub_00000001409F1D20(pOutput, nValue);
    }
    sub_00000001409F1B30(pOutput, pThis->pUnknownData, pThis->nUnknownSize);
}
