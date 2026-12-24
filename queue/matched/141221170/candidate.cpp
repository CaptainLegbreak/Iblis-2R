struct Unknown_1406DCD20
{
    void* p0;                  // 0x00
    void* p8;                  // 0x08 (non-null when there are unknown fields)
};
struct String_1406DCD20
{
    char* pData;               // 0x00
    unsigned long long nSize;  // 0x08
};
struct ExtensionSet_141221170
{
    char aData[0x28];
};

struct Message_141221170
{
    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }

    void* pVtbl;                         // 0x00
    ExtensionSet_141221170 tExtensions;  // 0x08
    Unknown_1406DCD20* pUnknown;         // 0x30
    unsigned int nHasBits;               // 0x38
    char unk0x3C[0x04];
    String_1406DCD20* pName;             // 0x40
    unsigned long long nValue;           // 0x48
};

void sub_00000001409F1D20(void* pTarget, int nValue);   // 0x00000001409F1D20
void sub_00000001409F1F00(void* pTarget, unsigned long long nValue);   // 0x00000001409F1F00
void sub_0000000140A02A20(int nField, const String_1406DCD20* pValue, void* pOutput);   // 0x0000000140A02A20
void Forward(Unknown_1406DCD20** ppUnknown, void* pOutput);   // 0x00000001409F2E00
// writes the extensions whose field numbers fall in [nStart, nEnd)
void sub_0000000140A32C30(ExtensionSet_141221170* pSet, int nStart, int nEnd, void* pOutput);   // 0x0000000140A32C30

// Serializes field 1 (a string) and field 2 (a 64-bit varint) when present, the extensions numbered 100 to 9999,
// then any unknown fields.
// 0x0000000141221170
void sub_0000000141221170(Message_141221170* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
        sub_0000000140A02A20(1, pThis->pName, pOutput);
    if (pThis->HasBit(1))
    {
        const unsigned long long nValue = pThis->nValue;
        sub_00000001409F1D20(pOutput, 16);
        sub_00000001409F1F00(pOutput, nValue);
    }
    sub_0000000140A32C30(&pThis->tExtensions, 100, 10000, pOutput);
    if (pThis->pUnknown && pThis->pUnknown->p8)
        Forward(&pThis->pUnknown, pOutput);
}
