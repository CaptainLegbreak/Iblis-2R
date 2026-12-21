struct String_14074CA20;

void sub_0000000140A6BA30(void* pOutput, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6BC10(void* pTarget, unsigned long long nValue);   // 0x0000000140A6BC10
void sub_0000000140A6B840(void* pOutput, void* pData, int nSize);   // 0x0000000140A6B840
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730

struct Message_141516100
{
    void* pVtbl;                            // 0x00
    void* pUnknownData;                     // 0x08
    int nUnknownSize;                       // 0x10
    unsigned char aPad14[0x1C];             // 0x14
    unsigned int nHasBits;                  // 0x30
    unsigned int nPad34;                    // 0x34
    String_14074CA20* pField1;              // 0x38
    String_14074CA20* pField2;              // 0x40
    String_14074CA20* pField3;              // 0x48
    String_14074CA20* pField4;              // 0x50
    int nField5;                            // 0x58

    void SerializeWithCachedSizes(void* pOutput);
};

// Lite message: four optional strings (fields 1 to 4), an optional int32 (field 5), then the unknown bytes.
// 0x0000000141516100
void Message_141516100::SerializeWithCachedSizes(void* pOutput)
{
    if (*(unsigned char*)&nHasBits & 1)
        sub_0000000140A7C730(1, pField1, pOutput);
    if ((unsigned char)(nHasBits >> 1) & 1)
        sub_0000000140A7C730(2, pField2, pOutput);
    if ((unsigned char)(nHasBits >> 2) & 1)
        sub_0000000140A7C730(3, pField3, pOutput);
    if ((unsigned char)(nHasBits >> 3) & 1)
        sub_0000000140A7C730(4, pField4, pOutput);
    if ((unsigned char)(nHasBits >> 4) & 1)
    {
        int nValue = nField5;
        sub_0000000140A6BA30(pOutput, 0x28);
        if (nValue < 0)
            sub_0000000140A6BC10(pOutput, (long long)nValue);
        else
            sub_0000000140A6BA30(pOutput, nValue);
    }
    sub_0000000140A6B840(pOutput, pUnknownData, nUnknownSize);
}
