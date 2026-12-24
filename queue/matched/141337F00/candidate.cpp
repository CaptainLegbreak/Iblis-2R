void sub_00000001409F1D20(void* pOutput, int nValue);   // 0x00000001409F1D20
struct String_1406DCD20;
void sub_0000000140A02A20(int nField, const String_1406DCD20* pValue, void* pOutput);   // 0x0000000140A02A20
void sub_0000000140A02D00(int nField, const void* pValue, void* pOutput);   // 0x0000000140A02D00
void sub_00000001409F1B30(void* pTarget, void* pData, int nSize);   // 0x00000001409F1B30

inline void WriteUInt32_141337F00(int nField, unsigned int nValue, void* pOutput)
{
    sub_00000001409F1D20(pOutput, nField << 3);
    sub_00000001409F1D20(pOutput, nValue);
}

struct Message_141337F00
{
    void* pVtbl;                            // 0x00
    void* pUnknownData;                     // 0x08
    int nUnknownSize;                       // 0x10
    char pad14[0x1C];
    unsigned int nHasBits;                  // 0x30
    int nCachedSize;                        // 0x34
    const String_1406DCD20* pField1;        // 0x38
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
// 0x0000000141337F00
void sub_0000000141337F00(Message_141337F00* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
        sub_0000000140A02A20(1, pThis->pField1, pOutput);
    if (pThis->HasBit(1))
        sub_0000000140A02D00(2, pThis->pField2, pOutput);
    if (pThis->HasBit(2))
        sub_0000000140A02D00(3, pThis->pField3, pOutput);
    if (pThis->HasBit(3))
        WriteUInt32_141337F00(4, pThis->nField4, pOutput);
    sub_00000001409F1B30(pOutput, pThis->pUnknownData, pThis->nUnknownSize);
}
