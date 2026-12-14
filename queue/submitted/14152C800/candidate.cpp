void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6BC10(void* pTarget, unsigned long long nValue);   // 0x0000000140A6BC10
void sub_0000000140A7C520(int nMode, float fValue, void* pArg);   // 0x0000000140A7C520
void sub_0000000140A6B840(void* pTarget, void* pData, int nSize);   // 0x0000000140A6B840

struct Message_14152C800
{
    char pad00[0x08];
    void* pUnknownFields;                   // 0x08
    int nUnknownFieldsSize;                 // 0x10
    char pad14[0x30 - 0x14];
    unsigned int nHasBits;                  // 0x30
    char pad34[0x38 - 0x34];
    int nFirst;                             // 0x38
    float fSecond;                          // 0x3C

    bool HasBit(int nBit) const { return (nHasBits >> nBit) & 1; }
};

// Writes field 1 (int32, sign-extended varint), field 2 (float) and the unknown fields to the output stream.
// 0x000000014152C800
void sub_000000014152C800(Message_14152C800* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
    {
        int nValue = pThis->nFirst;
        sub_0000000140A6BA30(pOutput, 8);
        if (nValue < 0)
        {
            sub_0000000140A6BC10(pOutput, (long long)nValue);
        }
        else
        {
            sub_0000000140A6BA30(pOutput, nValue);
        }
    }
    if (pThis->HasBit(1))
    {
        sub_0000000140A7C520(2, pThis->fSecond, pOutput);
    }
    sub_0000000140A6B840(pOutput, pThis->pUnknownFields, pThis->nUnknownFieldsSize);
}
