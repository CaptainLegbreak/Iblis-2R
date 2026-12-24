struct String_1406DCD20;
void sub_00000001409F1D20(void* pOutput, int nValue);   // 0x00000001409F1D20
void sub_00000001409F1F00(void* pTarget, unsigned long long nValue);   // 0x00000001409F1F00
void sub_0000000140A02A20(int nField, const String_1406DCD20* pValue, void* pOutput);   // 0x0000000140A02A20
void sub_00000001409F1B30(void* pTarget, void* pData, int nSize);   // 0x00000001409F1B30

inline void WriteUInt64_141482900(int nField, unsigned long long nValue, void* pOutput)
{
    sub_00000001409F1D20(pOutput, nField << 3);
    sub_00000001409F1F00(pOutput, nValue);
}

struct Message_141482900
{
    void* pVtbl;                            // 0x00
    void* pUnknownData;                     // 0x08
    int nUnknownSize;                       // 0x10
    char pad14[0x1C];
    unsigned int nHasBits;                  // 0x30
    int nCachedSize;                        // 0x34
    const String_1406DCD20* pField1;        // 0x38
    unsigned long long nField2;             // 0x40
    const String_1406DCD20* pField10;       // 0x48
    const String_1406DCD20* pField20;       // 0x50

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};

// SerializeWithCachedSizes (lite): field 1 (string), field 2 (64-bit varint), fields 10 and 20 (strings) when
// present, then the unknown-field bytes.
// 0x0000000141482900
void sub_0000000141482900(Message_141482900* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
        sub_0000000140A02A20(1, pThis->pField1, pOutput);
    if (pThis->HasBit(1))
        WriteUInt64_141482900(2, pThis->nField2, pOutput);
    if (pThis->HasBit(2))
        sub_0000000140A02A20(10, pThis->pField10, pOutput);
    if (pThis->HasBit(3))
        sub_0000000140A02A20(20, pThis->pField20, pOutput);
    sub_00000001409F1B30(pOutput, pThis->pUnknownData, pThis->nUnknownSize);
}
