struct Unknown_14074CA20
{
    void* p0;                  // 0x00
    void* p8;                           // 0x08 (non-null when there are unknown fields)
};

struct String_14074CA20;

struct Message_1411D1BC0
{
    void* pVtbl;                            // 0x00
    Unknown_14074CA20* pUnknown;            // 0x08
    unsigned int nHasBits;                  // 0x10
    char unk0x14[0x04];
    String_14074CA20* pField1;              // 0x18
    union
    {
        unsigned long long nField10;        // 0x20
        String_14074CA20* pString;          // 0x20 (fields 11 to 13)
    };
    int nValueCase;                         // 0x28
};

void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6BC10(void* pTarget, unsigned long long nValue);   // 0x0000000140A6BC10
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730
void Forward(Unknown_14074CA20** ppUnknown, void* pOutput);   // 0x0000000140A6CB10

// Serializes an optional string (field 1) and a oneof of a 64-bit varint (field 10) or a string (fields 11 to 13),
// then any unknown fields.
// 0x00000001411D1BC0
void sub_00000001411D1BC0(Message_1411D1BC0* pThis, void* pOutput)
{
    if (*(unsigned char*)&pThis->nHasBits & 1)
        sub_0000000140A7C730(1, pThis->pField1, pOutput);
    if (pThis->nValueCase == 10)
    {
        const unsigned long long nValue = pThis->nField10;
        sub_0000000140A6BA30(pOutput, 0x50);
        sub_0000000140A6BC10(pOutput, nValue);
    }
    if (pThis->nValueCase == 11)
        sub_0000000140A7C730(11, pThis->pString, pOutput);
    if (pThis->nValueCase == 12)
        sub_0000000140A7C730(12, pThis->pString, pOutput);
    if (pThis->nValueCase == 13)
        sub_0000000140A7C730(13, pThis->pString, pOutput);
    if (pThis->pUnknown && pThis->pUnknown->p8)
        Forward(&pThis->pUnknown, pOutput);
}
