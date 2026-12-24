// Serializes a small lite message: fields 1 and 2 (32-bit varints) and field 3 (a string) when present, then the
// unknown fields' raw bytes.
struct String_1406DCD20
{
    char* pData;               // 0x00
    unsigned long long nSize;  // 0x08
};

void sub_00000001409F1D20(void* pTarget, int nValue);   // 0x00000001409F1D20
void sub_0000000140A02A20(int nField, const String_1406DCD20* pValue, void* pOutput);   // 0x0000000140A02A20
void sub_00000001409F1B30(void* pTarget, void* pData, int nSize);   // 0x00000001409F1B30

inline void WriteUInt32_141346E50(int nField, unsigned int nValue, void* pOutput)
{
    sub_00000001409F1D20(pOutput, nField << 3);
    sub_00000001409F1D20(pOutput, static_cast<int>(nValue));
}

struct Message_141346E50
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
    String_1406DCD20* pName;             // 0x40
};

// 0x0000000141346E50
void sub_0000000141346E50(Message_141346E50* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
        WriteUInt32_141346E50(1, pThis->nFirst, pOutput);
    if (pThis->HasBit(1))
        WriteUInt32_141346E50(2, pThis->nSecond, pOutput);
    if (pThis->HasBit(2))
        sub_0000000140A02A20(3, pThis->pName, pOutput);
    sub_00000001409F1B30(pOutput, pThis->pUnknownData, pThis->nUnknownSize);
}
