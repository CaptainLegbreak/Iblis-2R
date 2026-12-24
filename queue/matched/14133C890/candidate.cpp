struct String_1406DCD20;
void sub_0000000140A02A20(int nField, const String_1406DCD20* pValue, void* pOutput);   // 0x0000000140A02A20
void sub_00000001409F1D20(void* pTarget, int nValue);   // 0x00000001409F1D20
void sub_00000001409F1F00(void* pTarget, unsigned long long nValue);   // 0x00000001409F1F00
void sub_00000001409F1B30(void* pTarget, void* pData, int nSize);   // 0x00000001409F1B30

struct Message_14133C890
{
    void* pVtbl;                            // 0x00
    void* pUnknownData;                     // 0x08
    int nUnknownSize;                       // 0x10
    char pad14[0x30 - 0x14];                // 0x14
    unsigned int nHasBits;                  // 0x30
    char pad34[0x4];                        // 0x34
    String_1406DCD20* pName;                // 0x38
    int nValue;                             // 0x40

    bool HasBit(int nBit) const { return (nHasBits >> nBit) & 1; }
};

// Writes field 1 (an int32 varint, sign-extended when negative) and field 2 (a string), then the unknown-field bytes.
// 0x000000014133C890
void sub_000000014133C890(Message_14133C890* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
    {
        int nValue = pThis->nValue;
        sub_00000001409F1D20(pOutput, 8);
        if (nValue < 0)
            sub_00000001409F1F00(pOutput, (long long)nValue);
        else
            sub_00000001409F1D20(pOutput, nValue);
    }
    if (pThis->HasBit(1))
        sub_0000000140A02A20(2, pThis->pName, pOutput);
    sub_00000001409F1B30(pOutput, pThis->pUnknownData, pThis->nUnknownSize);
}
