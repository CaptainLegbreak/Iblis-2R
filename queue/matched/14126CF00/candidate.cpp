// 0x000000014126CF00  serializes a message with an optional string (field 1), an optional sub-message (field 2)
// and an optional 64-bit varint (field 3), then any unknown fields.

struct Unknown_14074CA20
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08 (non-null when there are unknown fields)
};

struct String_14074CA20;

struct Message_14126CF00
{
    void* pVtbl;                        // 0x00
    Unknown_14074CA20* pUnknown;        // 0x08
    unsigned int nHasBits;              // 0x10
    char unk0x14[0x04];
    const String_14074CA20* pFirst;     // 0x18
    const void* pSecond;                // 0x20
    unsigned long long nThird;          // 0x28

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};

void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6BC10(void* pTarget, unsigned long long nValue);   // 0x0000000140A6BC10
void sub_0000000140A7C490(int nKind, int nId, void* pEvent);   // 0x0000000140A7C490
void sub_0000000140A7CA10(int nField, const void* pValue, void* pOutput);   // 0x0000000140A7CA10
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730
void Forward(Unknown_14074CA20** ppUnknown, void* pOutput);   // 0x0000000140A6CB10

// 0x000000014126CF00
void sub_000000014126CF00(Message_14126CF00* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
        sub_0000000140A7C730(1, pThis->pFirst, pOutput);
    if (pThis->HasBit(1))
        sub_0000000140A7CA10(2, pThis->pSecond, pOutput);
    if (pThis->HasBit(2))
    {
        const unsigned long long nValue = pThis->nThird;
        sub_0000000140A6BA30(pOutput, 0x18);
        sub_0000000140A6BC10(pOutput, nValue);
    }
    if (pThis->pUnknown && pThis->pUnknown->p8)
        Forward(&pThis->pUnknown, pOutput);
}
