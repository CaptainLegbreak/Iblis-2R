struct Unknown_14074CA20
{
    void* p0;                  // 0x00
    void* p8;                           // 0x08 (non-null when there are unknown fields)
};

struct String_14074CA20;

struct Message_14071DB90
{
    void* pVtbl;                            // 0x00
    Unknown_14074CA20* pUnknown;            // 0x08
    unsigned int nHasBits;                  // 0x10
    char unk0x14[0x04];
    String_14074CA20* pField1;              // 0x18
    String_14074CA20* pField2;              // 0x20
    String_14074CA20* pField3;              // 0x28
    bool bField4;                           // 0x30
};

void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6BC10(void* pTarget, unsigned long long nValue);   // 0x0000000140A6BC10
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730
void Forward(Unknown_14074CA20** ppUnknown, void* pOutput);   // 0x0000000140A6CB10

// Serializes a message with three optional strings (fields 1 to 3) and an optional bool (field 4),
// then any unknown fields.
// 0x000000014071DB90
void sub_000000014071DB90(Message_14071DB90* pThis, void* pOutput)
{
    if (*(unsigned char*)&pThis->nHasBits & 1)
        sub_0000000140A7C730(1, pThis->pField1, pOutput);
    if ((unsigned char)(pThis->nHasBits >> 1) & 1)
        sub_0000000140A7C730(2, pThis->pField2, pOutput);
    if ((unsigned char)(pThis->nHasBits >> 2) & 1)
        sub_0000000140A7C730(3, pThis->pField3, pOutput);
    if ((unsigned char)(pThis->nHasBits >> 3) & 1)
    {
        const bool bValue = pThis->bField4;
        sub_0000000140A6BA30(pOutput, 0x20);
        sub_0000000140A6BA30(pOutput, bValue ? 1 : 0);
    }
    if (pThis->pUnknown && pThis->pUnknown->p8)
        Forward(&pThis->pUnknown, pOutput);
}
