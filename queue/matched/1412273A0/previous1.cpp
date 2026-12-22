// 0x00000001412273A0  serializes a message with two optional 32-bit integers (fields 1 and 2), an optional
// sub-message (field 3) and an optional string (field 4), then any unknown fields.

struct Unknown_14074CA20
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08 (non-null when there are unknown fields)
};

struct String_14074CA20;

struct Message_1412273A0
{
    void* pVtbl;                        // 0x00
    Unknown_14074CA20* pUnknown;        // 0x08
    unsigned int nHasBits;              // 0x10
    char unk0x14[0x04];
    int nFirst;                         // 0x18
    int nSecond;                        // 0x1C
    const void* pThird;                 // 0x20
    const String_14074CA20* pFourth;    // 0x28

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

// 0x00000001412273A0
void sub_00000001412273A0(Message_1412273A0* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
        sub_0000000140A7C490(1, pThis->nFirst, pOutput);
    if (pThis->HasBit(1))
        sub_0000000140A7C490(2, pThis->nSecond, pOutput);
    if (pThis->HasBit(2))
        sub_0000000140A7CA10(3, pThis->pThird, pOutput);
    if (pThis->HasBit(3))
        sub_0000000140A7C730(4, pThis->pFourth, pOutput);
    if (pThis->pUnknown && pThis->pUnknown->p8)
        Forward(&pThis->pUnknown, pOutput);
}
