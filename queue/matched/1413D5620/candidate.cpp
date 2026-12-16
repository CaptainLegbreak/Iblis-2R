// Serializes a small lite message: fields 1 and 2 (32-bit varints) and field 3 (a string) when present, then the
// unknown fields' raw bytes.
struct String_14074CA20
{
    char* pData;               // 0x00
    unsigned long long nSize;  // 0x08
};

void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730
void sub_0000000140A6B840(void* pTarget, void* pData, int nSize);   // 0x0000000140A6B840

inline void WriteUInt32_1413D5620(int nField, unsigned int nValue, void* pOutput)
{
    sub_0000000140A6BA30(pOutput, nField << 3);
    sub_0000000140A6BA30(pOutput, static_cast<int>(nValue));
}

struct Message_1413D5620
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
    unsigned int nFirst;                 // 0x38
    unsigned int nSecond;                // 0x3C
    String_14074CA20* pName;             // 0x40
};

// 0x00000001413D5620
void sub_00000001413D5620(Message_1413D5620* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
        WriteUInt32_1413D5620(1, pThis->nFirst, pOutput);
    if (pThis->HasBit(1))
        WriteUInt32_1413D5620(2, pThis->nSecond, pOutput);
    if (pThis->HasBit(2))
        sub_0000000140A7C730(3, pThis->pName, pOutput);
    sub_0000000140A6B840(pOutput, pThis->pUnknownData, pThis->nUnknownSize);
}
