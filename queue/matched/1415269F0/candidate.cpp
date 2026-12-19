void sub_0000000140A7C520(int nMode, float fValue, void* pArg);   // 0x0000000140A7C520
void sub_0000000140A6B840(void* pTarget, void* pData, int nSize);   // 0x0000000140A6B840

struct Message_1415269F0
{
    void* pVtbl;                         // 0x00
    char* pUnknownData;                  // 0x08
    int nUnknownSize;                    // 0x10
    char pad14[0x30 - 0x14];
    unsigned int nHasBits;               // 0x30
    char pad34[0x38 - 0x34];
    float fX;                            // 0x38
    float fY;                            // 0x3C
    float fZ;                            // 0x40
    float fW;                            // 0x44

    bool HasBit(int nBit) const { return (nHasBits >> nBit) & 1; }
};

// Writes fields 1 to 4 (floats) when present, then the unknown fields' raw bytes.
// 0x00000001415269F0
void sub_00000001415269F0(Message_1415269F0* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
        sub_0000000140A7C520(1, pThis->fX, pOutput);
    if (pThis->HasBit(1))
        sub_0000000140A7C520(2, pThis->fY, pOutput);
    if (pThis->HasBit(2))
        sub_0000000140A7C520(3, pThis->fZ, pOutput);
    if (pThis->HasBit(3))
        sub_0000000140A7C520(4, pThis->fW, pOutput);
    sub_0000000140A6B840(pOutput, pThis->pUnknownData, pThis->nUnknownSize);
}
