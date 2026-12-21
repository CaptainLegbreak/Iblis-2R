struct String_14074CA20;
void sub_0000000140A6BA30(void* pOutput, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6BC10(void* pTarget, unsigned long long nValue);   // 0x0000000140A6BC10
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730
void sub_0000000140A6B840(void* pTarget, void* pData, int nSize);   // 0x0000000140A6B840

inline void WriteUInt64_1413C73C0(int nField, unsigned long long nValue, void* pOutput)
{
    sub_0000000140A6BA30(pOutput, nField << 3);
    sub_0000000140A6BC10(pOutput, nValue);
}

struct Message_1413C73C0
{
    void* pVtbl;                            // 0x00
    void* pUnknownData;                     // 0x08
    int nUnknownSize;                       // 0x10
    char pad14[0x1C];
    unsigned int nHasBits;                  // 0x30
    int nCachedSize;                        // 0x34
    unsigned long long nField1;             // 0x38
    unsigned long long nField2;             // 0x40
    unsigned long long nField3;             // 0x48
    unsigned long long nField4;             // 0x50

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};

// SerializeWithCachedSizes (lite): fields 1 to 4 (64-bit varints) when present, then the unknown-field bytes.
// 0x00000001413C73C0
void sub_00000001413C73C0(Message_1413C73C0* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
        WriteUInt64_1413C73C0(1, pThis->nField1, pOutput);
    if (pThis->HasBit(1))
        WriteUInt64_1413C73C0(2, pThis->nField2, pOutput);
    if (pThis->HasBit(2))
        WriteUInt64_1413C73C0(3, pThis->nField3, pOutput);
    if (pThis->HasBit(3))
        WriteUInt64_1413C73C0(4, pThis->nField4, pOutput);
    sub_0000000140A6B840(pOutput, pThis->pUnknownData, pThis->nUnknownSize);
}
