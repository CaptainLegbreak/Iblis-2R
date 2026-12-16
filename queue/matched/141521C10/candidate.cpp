struct String_14074CA20
{
    char* pData;               // 0x00
    unsigned long long nSize;  // 0x08
};

void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730
void sub_0000000140A7C520(int nMode, float fValue, void* pArg);   // 0x0000000140A7C520
void sub_0000000140A6B840(void* pTarget, void* pData, int nSize);   // 0x0000000140A6B840

struct Message_141521C10
{
    void* pVtbl;                         // 0x00
    char* pUnknownData;                  // 0x08
    int nUnknownSize;                    // 0x10
    char pad14[0x30 - 0x14];
    unsigned int nHasBits;               // 0x30
    char pad34[0x38 - 0x34];
    String_14074CA20* pName;             // 0x38
    bool bFlag;                          // 0x40
    char pad41[0x44 - 0x41];
    float fValue;                        // 0x44

    bool HasBit(int nBit) const { return (nHasBits >> nBit) & 1; }
};

// Writes field 10 (string), field 20 (bool) and field 30 (float) when present, then the unknown fields' raw bytes.
// 0x0000000141521C10
void sub_0000000141521C10(Message_141521C10* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
        sub_0000000140A7C730(10, pThis->pName, pOutput);
    if (pThis->HasBit(1))
    {
        bool bValue = pThis->bFlag;
        sub_0000000140A6BA30(pOutput, 0xA0);
        sub_0000000140A6BA30(pOutput, bValue ? 1 : 0);
    }
    if (pThis->HasBit(2))
        sub_0000000140A7C520(30, pThis->fValue, pOutput);
    sub_0000000140A6B840(pOutput, pThis->pUnknownData, pThis->nUnknownSize);
}
