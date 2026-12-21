struct Unknown_14074CA20
{
    void* p0;                  // 0x00
    void* p8;                           // 0x08 (non-null when there are unknown fields)
};

struct String_14074CA20;

struct Message_140759A60
{
    void* pVtbl;                            // 0x00
    Unknown_14074CA20* pUnknown;            // 0x08
    unsigned int nHasBits;                  // 0x10
    char unk0x14[0x04];
    unsigned long long nField2;             // 0x18
    String_14074CA20* pField3;              // 0x20
    int nField1;                            // 0x28
};

void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6BC10(void* pTarget, unsigned long long nValue);   // 0x0000000140A6BC10
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730
void Forward(Unknown_14074CA20** ppUnknown, void* pOutput);   // 0x0000000140A6CB10

// WriteVarint32SignExtended: negative values go out as 64-bit varints.
static inline void WriteInt32_140759A60(void* pOutput, int nValue)
{
    if (nValue < 0)
        sub_0000000140A6BC10(pOutput, (unsigned long long)(long long)nValue);
    else
        sub_0000000140A6BA30(pOutput, nValue);
}

// Serializes a message with an optional int32 (field 1), an optional 64-bit varint (field 2) and an optional
// string (field 3), then any unknown fields.
// 0x0000000140759A60
void sub_0000000140759A60(Message_140759A60* pThis, void* pOutput)
{
    if (*(unsigned char*)&pThis->nHasBits & 1)
    {
        const int nValue = pThis->nField1;
        sub_0000000140A6BA30(pOutput, 8);
        WriteInt32_140759A60(pOutput, nValue);
    }
    if ((unsigned char)(pThis->nHasBits >> 1) & 1)
    {
        const unsigned long long nValue = pThis->nField2;
        sub_0000000140A6BA30(pOutput, 0x10);
        sub_0000000140A6BC10(pOutput, nValue);
    }
    if ((unsigned char)(pThis->nHasBits >> 2) & 1)
        sub_0000000140A7C730(3, pThis->pField3, pOutput);
    if (pThis->pUnknown && pThis->pUnknown->p8)
        Forward(&pThis->pUnknown, pOutput);
}
