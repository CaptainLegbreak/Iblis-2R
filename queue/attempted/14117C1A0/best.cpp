// 0x000000014117C1A0  serializes a message with one packed repeated 64-bit varint field (field 1): the tag and the
// cached byte size once when the field is not empty, then each value; then any unknown fields.

struct Unknown_14074CA20
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08 (non-null when there are unknown fields)
};

struct Message_14117C1A0
{
    void* pVtbl;                        // 0x00
    Unknown_14074CA20* pUnknown;        // 0x08
    char unk0x10[0x08];
    unsigned long long* pValues;        // 0x18
    int nValues;                        // 0x20
    int nCapacity;                      // 0x24
    int nCachedSize;                    // 0x28
};

void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6BC10(void* pTarget, unsigned long long nValue);   // 0x0000000140A6BC10
void Forward(Unknown_14074CA20** ppUnknown, void* pOutput);   // 0x0000000140A6CB10

// 0x000000014117C1A0
void sub_000000014117C1A0(Message_14117C1A0* pThis, void* pOutput)
{
    if (pThis->nValues > 0)
    {
        sub_0000000140A6BA30(pOutput, 10);
        sub_0000000140A6BA30(pOutput, pThis->nCachedSize);
    }
    for (int i = 0; i < pThis->nValues; ++i)
        sub_0000000140A6BC10(pOutput, pThis->pValues[i]);
    if (pThis->pUnknown && pThis->pUnknown->p8)
        Forward(&pThis->pUnknown, pOutput);
}
