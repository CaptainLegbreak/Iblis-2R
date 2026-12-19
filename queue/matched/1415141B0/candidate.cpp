// Serializes a small lite message: fields 1 to 3 (32-bit varints) and field 4 (a string) when present, then the
// unknown fields' raw bytes.
struct String_14074CA20
{
    char* pData;               // 0x00
    unsigned long long nSize;  // 0x08
};

struct Message_1415141B0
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
    unsigned int nField1;                // 0x38
    unsigned int nField2;                // 0x3C
    String_14074CA20* pField4;           // 0x40
    unsigned int nField3;                // 0x48
};

void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730
void sub_0000000140A6B840(void* pTarget, void* pData, int nSize);   // 0x0000000140A6B840

// 0x00000001415141B0
void sub_00000001415141B0(Message_1415141B0* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
    {
        const unsigned int nValue = pThis->nField1;
        sub_0000000140A6BA30(pOutput, 8);
        sub_0000000140A6BA30(pOutput, nValue);
    }
    if (pThis->HasBit(1))
    {
        const unsigned int nValue = pThis->nField2;
        sub_0000000140A6BA30(pOutput, 0x10);
        sub_0000000140A6BA30(pOutput, nValue);
    }
    if (pThis->HasBit(2))
    {
        const unsigned int nValue = pThis->nField3;
        sub_0000000140A6BA30(pOutput, 0x18);
        sub_0000000140A6BA30(pOutput, nValue);
    }
    if (pThis->HasBit(3))
        sub_0000000140A7C730(4, pThis->pField4, pOutput);
    sub_0000000140A6B840(pOutput, pThis->pUnknownData, pThis->nUnknownSize);
}
