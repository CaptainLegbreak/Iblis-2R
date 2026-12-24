struct String_1406DCD20;

void sub_00000001409F1D20(void* pOutput, int nValue);   // 0x00000001409F1D20
void sub_00000001409F1F00(void* pTarget, unsigned long long nValue);   // 0x00000001409F1F00
void sub_00000001409F1B30(void* pOutput, void* pData, int nSize);   // 0x00000001409F1B30
void sub_0000000140A02A20(int nField, const String_1406DCD20* pValue, void* pOutput);   // 0x0000000140A02A20

struct Message_141487AC0
{
    void* pVtbl;                            // 0x00
    void* pUnknownData;                     // 0x08
    int nUnknownSize;                       // 0x10
    unsigned char aPad14[0x1C];             // 0x14
    unsigned int nHasBits;                  // 0x30
    unsigned int nPad34;                    // 0x34
    String_1406DCD20* pField1;              // 0x38
    String_1406DCD20* pField2;              // 0x40
    String_1406DCD20* pField3;              // 0x48
    String_1406DCD20* pField4;              // 0x50
    int nField5;                            // 0x58

    void SerializeWithCachedSizes(void* pOutput);
};

// Lite message: four optional strings (fields 1 to 4), an optional int32 (field 5), then the unknown bytes.
// 0x0000000141487AC0
void Message_141487AC0::SerializeWithCachedSizes(void* pOutput)
{
    if (*(unsigned char*)&nHasBits & 1)
        sub_0000000140A02A20(1, pField1, pOutput);
    if ((unsigned char)(nHasBits >> 1) & 1)
        sub_0000000140A02A20(2, pField2, pOutput);
    if ((unsigned char)(nHasBits >> 2) & 1)
        sub_0000000140A02A20(3, pField3, pOutput);
    if ((unsigned char)(nHasBits >> 3) & 1)
        sub_0000000140A02A20(4, pField4, pOutput);
    if ((unsigned char)(nHasBits >> 4) & 1)
    {
        int nValue = nField5;
        sub_00000001409F1D20(pOutput, 0x28);
        if (nValue < 0)
            sub_00000001409F1F00(pOutput, (long long)nValue);
        else
            sub_00000001409F1D20(pOutput, nValue);
    }
    sub_00000001409F1B30(pOutput, pUnknownData, nUnknownSize);
}
