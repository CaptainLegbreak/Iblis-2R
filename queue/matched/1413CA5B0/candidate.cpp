void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6BC10(void* pTarget, unsigned long long nValue);   // 0x0000000140A6BC10
void sub_0000000140A6B840(void* pTarget, void* pData, int nSize);   // 0x0000000140A6B840

struct Message_1413CA5B0
{
    void* pVtbl;                         // 0x00
    char* pUnknownData;                  // 0x08
    int nUnknownSize;                    // 0x10
    char pad14[0x30 - 0x14];
    unsigned int nHasBits;               // 0x30
    char pad34[0x38 - 0x34];
    int nFirst;                          // 0x38
    int nSecond;                         // 0x3C
    unsigned long long nThird;           // 0x40

    bool HasBit(int nBit) const { return (nHasBits >> nBit) & 1; }
};

// Writes fields 1 and 2 (32-bit varints) and field 3 (64-bit varint) when present, then the unknown fields' raw bytes.
// 0x00000001413CA5B0
void sub_00000001413CA5B0(Message_1413CA5B0* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
    {
        int nValue = pThis->nFirst;
        sub_0000000140A6BA30(pOutput, 8);
        sub_0000000140A6BA30(pOutput, nValue);
    }
    if (pThis->HasBit(1))
    {
        int nValue = pThis->nSecond;
        sub_0000000140A6BA30(pOutput, 0x10);
        sub_0000000140A6BA30(pOutput, nValue);
    }
    if (pThis->HasBit(2))
    {
        unsigned long long nValue = pThis->nThird;
        sub_0000000140A6BA30(pOutput, 0x18);
        sub_0000000140A6BC10(pOutput, nValue);
    }
    sub_0000000140A6B840(pOutput, pThis->pUnknownData, pThis->nUnknownSize);
}
