struct Sub_14128CC70;
struct Output_14128CC70;

struct Unknown_14128CC70
{
    void* p00;          // 0x00
    void* pFields;      // 0x08
};

struct Metadata_14128CC70
{
    Unknown_14128CC70* pUnknown;   // 0x00
};

struct Msg_14128CC70
{
    const void* pVtbl;              // 0x00
    Metadata_14128CC70 tMetadata;   // 0x08
    volatile unsigned aHasBits[1];  // 0x10
    int nCachedSize;                // 0x14
    Sub_14128CC70* pFirst;          // 0x18
    Sub_14128CC70* pSecond;         // 0x20
    void* pThird;                   // 0x28
};

void sub_0000000140A7C730(int nField, Sub_14128CC70* pMessage, Output_14128CC70* pOutput);   // 0x0000000140A7C730
void sub_0000000140A7CA10(int nField, void* pValue, Output_14128CC70* pOutput);   // 0x0000000140A7CA10
void sub_0000000140A6CB10(Metadata_14128CC70* pMetadata, Output_14128CC70* pOutput);   // 0x0000000140A6CB10

// Writes the set fields of the message, then its unknown fields.
// 0x000000014128CC70
void sub_000000014128CC70(Msg_14128CC70* pThis, Output_14128CC70* pOutput)
{
    if (pThis->aHasBits[0] & 1)
        sub_0000000140A7C730(1, pThis->pFirst, pOutput);
    if ((pThis->aHasBits[0] >> 1) & 1)
        sub_0000000140A7C730(2, pThis->pSecond, pOutput);
    if ((pThis->aHasBits[0] >> 2) & 1)
        sub_0000000140A7CA10(3, pThis->pThird, pOutput);
    if (pThis->tMetadata.pUnknown && pThis->tMetadata.pUnknown->pFields)
        sub_0000000140A6CB10(&pThis->tMetadata, pOutput);
}
