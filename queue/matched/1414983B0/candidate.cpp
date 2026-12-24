void sub_0000000140A02810(int nMode, float fValue, void* pArg);   // 0x0000000140A02810
void sub_00000001409F1B30(void* pTarget, void* pData, int nSize);   // 0x00000001409F1B30

struct Message_1414983B0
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
// 0x00000001414983B0
void sub_00000001414983B0(Message_1414983B0* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
        sub_0000000140A02810(1, pThis->fX, pOutput);
    if (pThis->HasBit(1))
        sub_0000000140A02810(2, pThis->fY, pOutput);
    if (pThis->HasBit(2))
        sub_0000000140A02810(3, pThis->fZ, pOutput);
    if (pThis->HasBit(3))
        sub_0000000140A02810(4, pThis->fW, pOutput);
    sub_00000001409F1B30(pOutput, pThis->pUnknownData, pThis->nUnknownSize);
}
