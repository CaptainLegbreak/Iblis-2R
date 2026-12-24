struct String_1406DCD20;
void sub_00000001409F1D20(void* pOutput, int nValue);   // 0x00000001409F1D20
void sub_00000001409F1F00(void* pTarget, unsigned long long nValue);   // 0x00000001409F1F00
void sub_0000000140A02A20(int nField, const String_1406DCD20* pValue, void* pOutput);   // 0x0000000140A02A20
void sub_00000001409F1B30(void* pTarget, void* pData, int nSize);   // 0x00000001409F1B30

inline void WriteUInt64_141338F70(int nField, unsigned long long nValue, void* pOutput)
{
    sub_00000001409F1D20(pOutput, nField << 3);
    sub_00000001409F1F00(pOutput, nValue);
}

struct Message_141338F70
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
// 0x0000000141338F70
void sub_0000000141338F70(Message_141338F70* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
        WriteUInt64_141338F70(1, pThis->nField1, pOutput);
    if (pThis->HasBit(1))
        WriteUInt64_141338F70(2, pThis->nField2, pOutput);
    if (pThis->HasBit(2))
        WriteUInt64_141338F70(3, pThis->nField3, pOutput);
    if (pThis->HasBit(3))
        WriteUInt64_141338F70(4, pThis->nField4, pOutput);
    sub_00000001409F1B30(pOutput, pThis->pUnknownData, pThis->nUnknownSize);
}
