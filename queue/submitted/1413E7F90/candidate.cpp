void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6BC10(void* pTarget, unsigned long long nValue);   // 0x0000000140A6BC10
struct String_14074CA20;
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730
void sub_0000000140A7CA10(int nField, const void* pValue, void* pOutput);   // 0x0000000140A7CA10
void sub_0000000140A6B840(void* pOutput, void* pData, int nSize);   // 0x0000000140A6B840

struct Message_1413E7F90
{
    void* pVtable;                      // 0x00
    void* pUnknownData;                 // 0x08
    int nUnknownSize;                   // 0x10
    char pad14[0x1C];                   // 0x14
    unsigned int nHasBits;              // 0x30
    char pad34[4];                      // 0x34
    unsigned long long nFirst;          // 0x38
    String_14074CA20* pSecond;          // 0x40
    void* pThird;                       // 0x48

    bool HasBit(int nBit) const { return (nHasBits >> nBit) & 1; }
};

// Writes field 1 (a varint), field 2 (a string), field 3 (a message), then the unknown fields.
// 0x00000001413E7F90
void sub_00000001413E7F90(Message_1413E7F90* pMessage, void* pOutput)
{
    if (pMessage->HasBit(0))
    {
        unsigned long long nValue = pMessage->nFirst;
        sub_0000000140A6BA30(pOutput, 8);
        sub_0000000140A6BC10(pOutput, nValue);
    }
    if (pMessage->HasBit(1))
        sub_0000000140A7C730(2, pMessage->pSecond, pOutput);
    if (pMessage->HasBit(2))
        sub_0000000140A7CA10(3, pMessage->pThird, pOutput);
    sub_0000000140A6B840(pOutput, pMessage->pUnknownData, pMessage->nUnknownSize);
}
