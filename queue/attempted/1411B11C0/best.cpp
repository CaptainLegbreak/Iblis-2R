struct Unknown_14074CA20
{
    void* p0;                  // 0x00
    void* p8;                           // 0x08 (non-null when there are unknown fields)
};

struct String_14074CA20;

struct Message_1411B11C0
{
    void* pVtbl;                            // 0x00
    Unknown_14074CA20* pUnknown;            // 0x08
    unsigned int nHasBits;                  // 0x10
    char unk0x14[0x04];
    String_14074CA20* pName;                // 0x18
    unsigned long long* pValues;            // 0x20 (repeated uint64, packed)
    int nValues;                            // 0x28
    char unk0x2C[0x04];
    int nValuesCachedSize;                  // 0x30
};

void sub_0000000140A6BA30(void* pOutput, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6BC10(void* pTarget, unsigned long long nValue);   // 0x0000000140A6BC10
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730
void Forward(Unknown_14074CA20** ppUnknown, void* pOutput);   // 0x0000000140A6CB10

// Serializes a message with an optional string (field 1) and a packed repeated 64-bit varint (field 2), then any
// unknown fields.
// 0x00000001411B11C0
void sub_00000001411B11C0(Message_1411B11C0* pThis, void* pOutput)
{
    if (pThis->nHasBits & 1)
        sub_0000000140A7C730(1, pThis->pName, pOutput);
    if (pThis->nValues > 0)
    {
        sub_0000000140A6BA30(pOutput, 0x12);
        sub_0000000140A6BA30(pOutput, pThis->nValuesCachedSize);
    }
    for (int i = 0; i < pThis->nValues; i++)
        sub_0000000140A6BC10(pOutput, pThis->pValues[i]);
    if (pThis->pUnknown && pThis->pUnknown->p8)
        Forward(&pThis->pUnknown, pOutput);
}
