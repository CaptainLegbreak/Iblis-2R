void sub_0000000140A6BA30(void* pOutput, int nValue);   // 0x0000000140A6BA30
struct String_14074CA20;
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730
void sub_0000000140A7CA10(int nField, const void* pValue, void* pOutput);   // 0x0000000140A7CA10
void sub_0000000140A6B840(void* pTarget, void* pData, int nSize);   // 0x0000000140A6B840

inline void WriteUInt32_1413C6350(int nField, unsigned int nValue, void* pOutput)
{
    sub_0000000140A6BA30(pOutput, nField << 3);
    sub_0000000140A6BA30(pOutput, nValue);
}

struct Message_1413C6350
{
    void* pVtbl;                            // 0x00
    void* pUnknownData;                     // 0x08
    int nUnknownSize;                       // 0x10
    char pad14[0x1C];
    unsigned int nHasBits;                  // 0x30
    int nCachedSize;                        // 0x34
    const String_14074CA20* pField1;        // 0x38
    const void* pField2;                    // 0x40
    const void* pField3;                    // 0x48
    unsigned int nField4;                   // 0x50

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};

// SerializeWithCachedSizes (lite): fields 1 to 3 as strings or messages and field 4 as a 32-bit varint, when
// present, then the unknown-field bytes.
// 0x00000001413C6350
void sub_00000001413C6350(Message_1413C6350* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
        sub_0000000140A7C730(1, pThis->pField1, pOutput);
    if (pThis->HasBit(1))
        sub_0000000140A7CA10(2, pThis->pField2, pOutput);
    if (pThis->HasBit(2))
        sub_0000000140A7CA10(3, pThis->pField3, pOutput);
    if (pThis->HasBit(3))
        WriteUInt32_1413C6350(4, pThis->nField4, pOutput);
    sub_0000000140A6B840(pOutput, pThis->pUnknownData, pThis->nUnknownSize);
}
