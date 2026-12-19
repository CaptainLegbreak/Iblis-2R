struct Unknown_14074CA20
{
    void* p0;                  // 0x00
    void* p8;                  // 0x08 (non-null when there are unknown fields)
};
struct String_14074CA20
{
    char* pData;               // 0x00
    unsigned long long nSize;  // 0x08
};
struct ExtensionSet_1412A5CC0
{
    char aData[0x28];
};

struct Message_1412A5CC0
{
    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }

    void* pVtbl;                         // 0x00
    ExtensionSet_1412A5CC0 tExtensions;  // 0x08
    Unknown_14074CA20* pUnknown;         // 0x30
    unsigned int nHasBits;               // 0x38
    char unk0x3C[0x04];
    String_14074CA20* pName;             // 0x40
    unsigned long long nValue;           // 0x48
};

void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6BC10(void* pTarget, unsigned long long nValue);   // 0x0000000140A6BC10
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730
void Forward(Unknown_14074CA20** ppUnknown, void* pOutput);   // 0x0000000140A6CB10
// writes the extensions whose field numbers fall in [nStart, nEnd)
void sub_0000000140AACA80(ExtensionSet_1412A5CC0* pSet, int nStart, int nEnd, void* pOutput);   // 0x0000000140AACA80

// Serializes field 1 (a string) and field 2 (a 64-bit varint) when present, the extensions numbered 100 to 9999,
// then any unknown fields.
// 0x00000001412A5CC0
void sub_00000001412A5CC0(Message_1412A5CC0* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
        sub_0000000140A7C730(1, pThis->pName, pOutput);
    if (pThis->HasBit(1))
    {
        const unsigned long long nValue = pThis->nValue;
        sub_0000000140A6BA30(pOutput, 16);
        sub_0000000140A6BC10(pOutput, nValue);
    }
    sub_0000000140AACA80(&pThis->tExtensions, 100, 10000, pOutput);
    if (pThis->pUnknown && pThis->pUnknown->p8)
        Forward(&pThis->pUnknown, pOutput);
}
