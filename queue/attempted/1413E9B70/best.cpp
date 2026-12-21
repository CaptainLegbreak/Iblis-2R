struct String_14074CA20;

void sub_0000000140A6BA30(void* pOutput, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6B840(void* pOutput, void* pData, int nSize);   // 0x0000000140A6B840
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730
void sub_0000000140A7C5C0(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C5C0

struct Message_1413E9B70
{
    void* pVtbl;                            // 0x00
    void* pUnknownData;                     // 0x08
    int nUnknownSize;                       // 0x10
    unsigned char aPad14[0x1C];             // 0x14
    unsigned int nHasBits;                  // 0x30
    unsigned int nPad34;                    // 0x34
    String_14074CA20* pField1;              // 0x38
    String_14074CA20* pField2;              // 0x40
    String_14074CA20** ppField3;            // 0x48 (repeated string)
    int nField3;                            // 0x50
    unsigned char aPad54[0x0C];             // 0x54
    unsigned int nField4;                   // 0x60

    void SerializeWithCachedSizes(void* pOutput);
};

// Lite message: optional strings (fields 1 and 2), repeated string (field 3), optional uint32 (field 4), then the
// unknown-field bytes.
// 0x00000001413E9B70
void Message_1413E9B70::SerializeWithCachedSizes(void* pOutput)
{
    if (*(unsigned char*)&nHasBits & 1)
        sub_0000000140A7C730(1, pField1, pOutput);
    if ((unsigned char)(nHasBits >> 1) & 1)
        sub_0000000140A7C730(2, pField2, pOutput);
    for (int i = 0; i < nField3; i++)
        sub_0000000140A7C5C0(3, ppField3[i], pOutput);
    if ((unsigned char)(nHasBits >> 3) & 1)
    {
        unsigned int nValue = nField4;
        sub_0000000140A6BA30(pOutput, 0x20);
        sub_0000000140A6BA30(pOutput, nValue);
    }
    sub_0000000140A6B840(pOutput, pUnknownData, nUnknownSize);
}
