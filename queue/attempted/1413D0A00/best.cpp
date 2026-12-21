// Serializes a lite message: repeated bytes field 1, uint32 field 2, string field 3, uint32 field 4,
// then the unknown fields' raw bytes.
struct String_14074CA20
{
    char* pData;               // 0x00
    unsigned long long nSize;  // 0x08
};

struct Message_1413D0A00
{
    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }

    void* pVtbl;                         // 0x00
    char* pUnknownData;                  // 0x08
    int nUnknownSize;                    // 0x10
    char unk0x14[0x30 - 0x14];
    unsigned int nHasBits;               // 0x30
    char unk0x34[0x04];
    String_14074CA20** ppValues;         // 0x38
    int nValues;                         // 0x40
    char unk0x44[0x50 - 0x44];
    String_14074CA20* pName;             // 0x50
    unsigned int nSecond;                // 0x58
    unsigned int nFourth;                // 0x5C
};

void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A7C8A0(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C8A0
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730
void sub_0000000140A6B840(void* pTarget, void* pData, int nSize);   // 0x0000000140A6B840

// 0x00000001413D0A00
void sub_00000001413D0A00(Message_1413D0A00* pThis, void* pOutput)
{
    for (int i = 0; i < pThis->nValues; ++i)
        sub_0000000140A7C8A0(1, pThis->ppValues[i], pOutput);
    if (pThis->HasBit(1))
    {
        const unsigned int nValue = pThis->nSecond;
        sub_0000000140A6BA30(pOutput, 0x10);
        sub_0000000140A6BA30(pOutput, nValue);
    }
    if (pThis->HasBit(2))
        sub_0000000140A7C730(3, pThis->pName, pOutput);
    if (pThis->HasBit(3))
    {
        const unsigned int nValue = pThis->nFourth;
        sub_0000000140A6BA30(pOutput, 0x20);
        sub_0000000140A6BA30(pOutput, nValue);
    }
    sub_0000000140A6B840(pOutput, pThis->pUnknownData, pThis->nUnknownSize);
}
