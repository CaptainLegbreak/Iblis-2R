struct String_14074CA20;
void sub_0000000140A6BA30(void* pOutput, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730
void sub_0000000140A6B840(void* pTarget, void* pData, int nSize);   // 0x0000000140A6B840

inline void WriteUInt32_1413E5EC0(int nField, unsigned int nValue, void* pOutput)
{
    sub_0000000140A6BA30(pOutput, nField << 3);
    sub_0000000140A6BA30(pOutput, nValue);
}

struct Message_1413E5EC0
{
    void* pVtbl;                            // 0x00
    void* pUnknownData;                     // 0x08
    int nUnknownSize;                       // 0x10
    char pad14[0x1C];
    unsigned int nHasBits;                  // 0x30
    int nCachedSize;                        // 0x34
    const String_14074CA20* pField1;        // 0x38
    unsigned int nField2;                   // 0x40
    unsigned int nField3;                   // 0x44
    unsigned int nField4;                   // 0x48

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};

// SerializeWithCachedSizes (lite): field 1 (string), fields 2 to 4 (32-bit varints) when present, then the
// unknown-field bytes.
// 0x00000001413E5EC0
void sub_00000001413E5EC0(Message_1413E5EC0* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
        sub_0000000140A7C730(1, pThis->pField1, pOutput);
    if (pThis->HasBit(1))
        WriteUInt32_1413E5EC0(2, pThis->nField2, pOutput);
    if (pThis->HasBit(2))
        WriteUInt32_1413E5EC0(3, pThis->nField3, pOutput);
    if (pThis->HasBit(3))
        WriteUInt32_1413E5EC0(4, pThis->nField4, pOutput);
    sub_0000000140A6B840(pOutput, pThis->pUnknownData, pThis->nUnknownSize);
}
