// Serializes a small lite message: fields 1 to 3 (32-bit varints) and field 4 (a string) when present, then the
// unknown fields' raw bytes.
struct String_1406DCD20
{
    char* pData;               // 0x00
    unsigned long long nSize;  // 0x08
};

struct Message_141485B70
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
    String_1406DCD20* pField4;           // 0x40
    unsigned int nField3;                // 0x48
};

void sub_00000001409F1D20(void* pTarget, int nValue);   // 0x00000001409F1D20
void sub_0000000140A02A20(int nField, const String_1406DCD20* pValue, void* pOutput);   // 0x0000000140A02A20
void sub_00000001409F1B30(void* pTarget, void* pData, int nSize);   // 0x00000001409F1B30

// 0x0000000141485B70
void sub_0000000141485B70(Message_141485B70* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
    {
        const unsigned int nValue = pThis->nField1;
        sub_00000001409F1D20(pOutput, 8);
        sub_00000001409F1D20(pOutput, nValue);
    }
    if (pThis->HasBit(1))
    {
        const unsigned int nValue = pThis->nField2;
        sub_00000001409F1D20(pOutput, 0x10);
        sub_00000001409F1D20(pOutput, nValue);
    }
    if (pThis->HasBit(2))
    {
        const unsigned int nValue = pThis->nField3;
        sub_00000001409F1D20(pOutput, 0x18);
        sub_00000001409F1D20(pOutput, nValue);
    }
    if (pThis->HasBit(3))
        sub_0000000140A02A20(4, pThis->pField4, pOutput);
    sub_00000001409F1B30(pOutput, pThis->pUnknownData, pThis->nUnknownSize);
}
