// Serializes a small lite message: field 1 (a 32-bit varint), field 2 (a 64-bit varint) and field 3 (a string) when
// present, then the unknown fields' raw bytes.
struct String_14074CA20
{
    char* pData;               // 0x00
    unsigned long long nSize;  // 0x08
};

struct Message_14142ED30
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
    unsigned long long nValue;           // 0x38
    String_14074CA20* pName;             // 0x40
    unsigned int nId;                    // 0x48
};

void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6BC10(void* pTarget, unsigned long long nValue);   // 0x0000000140A6BC10
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730
void sub_0000000140A6B840(void* pTarget, void* pData, int nSize);   // 0x0000000140A6B840

// 0x000000014142ED30
void sub_000000014142ED30(Message_14142ED30* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
    {
        const unsigned int nId = pThis->nId;
        sub_0000000140A6BA30(pOutput, 8);
        sub_0000000140A6BA30(pOutput, nId);
    }
    if (pThis->HasBit(1))
    {
        const unsigned long long nValue = pThis->nValue;
        sub_0000000140A6BA30(pOutput, 0x10);
        sub_0000000140A6BC10(pOutput, nValue);
    }
    if (pThis->HasBit(2))
        sub_0000000140A7C730(3, pThis->pName, pOutput);
    sub_0000000140A6B840(pOutput, pThis->pUnknownData, pThis->nUnknownSize);
}
