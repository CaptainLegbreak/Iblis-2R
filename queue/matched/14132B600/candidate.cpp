struct String_1406DCD20;

void sub_00000001409F1D20(void* pOutput, int nValue);   // 0x00000001409F1D20
void sub_00000001409F1F00(void* pTarget, unsigned long long nValue);   // 0x00000001409F1F00
void sub_00000001409F1B30(void* pOutput, void* pData, int nSize);   // 0x00000001409F1B30
void sub_0000000140A02A20(int nField, const String_1406DCD20* pValue, void* pOutput);   // 0x0000000140A02A20

struct Message_14132B600
{
    void* pVtbl;                            // 0x00
    void* pUnknownData;                     // 0x08
    int nUnknownSize;                       // 0x10
    unsigned char aPad14[0x1C];             // 0x14
    unsigned int nHasBits;                  // 0x30
    unsigned int nPad34;                    // 0x34
    unsigned long long nField1;             // 0x38
    unsigned long long nField2;             // 0x40
    unsigned long long nField3;             // 0x48
    String_1406DCD20* pField4;              // 0x50

    void SerializeWithCachedSizes(void* pOutput);
};

// Lite message: three optional uint64 (fields 1 to 3), an optional string (field 4), then the unknown bytes.
// 0x000000014132B600
void Message_14132B600::SerializeWithCachedSizes(void* pOutput)
{
    if (*(unsigned char*)&nHasBits & 1)
    {
        unsigned long long nValue = nField1;
        sub_00000001409F1D20(pOutput, 8);
        sub_00000001409F1F00(pOutput, nValue);
    }
    if ((unsigned char)(nHasBits >> 1) & 1)
    {
        unsigned long long nValue = nField2;
        sub_00000001409F1D20(pOutput, 0x10);
        sub_00000001409F1F00(pOutput, nValue);
    }
    if ((unsigned char)(nHasBits >> 2) & 1)
    {
        unsigned long long nValue = nField3;
        sub_00000001409F1D20(pOutput, 0x18);
        sub_00000001409F1F00(pOutput, nValue);
    }
    if ((unsigned char)(nHasBits >> 3) & 1)
        sub_0000000140A02A20(4, pField4, pOutput);
    sub_00000001409F1B30(pOutput, pUnknownData, nUnknownSize);
}
