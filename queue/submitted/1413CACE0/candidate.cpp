struct String_14074CA20;
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730
void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6BC10(void* pTarget, unsigned long long nValue);   // 0x0000000140A6BC10
void sub_0000000140A6B840(void* pTarget, void* pData, int nSize);   // 0x0000000140A6B840

struct Message_1413CACE0
{
    void* pVtbl;                            // 0x00
    void* pUnknownData;                     // 0x08
    int nUnknownSize;                       // 0x10
    char pad14[0x30 - 0x14];                // 0x14
    unsigned int nHasBits;                  // 0x30
    char pad34[0x4];                        // 0x34
    String_14074CA20* pName;                // 0x38
    int nValue;                             // 0x40

    bool HasBit(int nBit) const { return (nHasBits >> nBit) & 1; }
};

// Writes field 1 (an int32 varint, sign-extended when negative) and field 2 (a string), then the unknown-field bytes.
// 0x00000001413CACE0
void sub_00000001413CACE0(Message_1413CACE0* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
    {
        int nValue = pThis->nValue;
        sub_0000000140A6BA30(pOutput, 8);
        if (nValue < 0)
            sub_0000000140A6BC10(pOutput, (long long)nValue);
        else
            sub_0000000140A6BA30(pOutput, nValue);
    }
    if (pThis->HasBit(1))
        sub_0000000140A7C730(2, pThis->pName, pOutput);
    sub_0000000140A6B840(pOutput, pThis->pUnknownData, pThis->nUnknownSize);
}
