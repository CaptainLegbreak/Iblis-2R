struct String_14074CA20;

void sub_0000000140A6BA30(void* pOutput, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6BC10(void* pTarget, unsigned long long nValue);   // 0x0000000140A6BC10
void sub_0000000140A6B840(void* pOutput, void* pData, int nSize);   // 0x0000000140A6B840
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730

struct Message_1413B9990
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
    String_14074CA20* pField4;              // 0x50

    void SerializeWithCachedSizes(void* pOutput);
};

// Lite message: three optional uint64 (fields 1 to 3), an optional string (field 4), then the unknown bytes.
// 0x00000001413B9990
void Message_1413B9990::SerializeWithCachedSizes(void* pOutput)
{
    if (*(unsigned char*)&nHasBits & 1)
    {
        unsigned long long nValue = nField1;
        sub_0000000140A6BA30(pOutput, 8);
        sub_0000000140A6BC10(pOutput, nValue);
    }
    if ((unsigned char)(nHasBits >> 1) & 1)
    {
        unsigned long long nValue = nField2;
        sub_0000000140A6BA30(pOutput, 0x10);
        sub_0000000140A6BC10(pOutput, nValue);
    }
    if ((unsigned char)(nHasBits >> 2) & 1)
    {
        unsigned long long nValue = nField3;
        sub_0000000140A6BA30(pOutput, 0x18);
        sub_0000000140A6BC10(pOutput, nValue);
    }
    if ((unsigned char)(nHasBits >> 3) & 1)
        sub_0000000140A7C730(4, pField4, pOutput);
    sub_0000000140A6B840(pOutput, pUnknownData, nUnknownSize);
}
