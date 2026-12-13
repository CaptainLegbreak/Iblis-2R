// Writes a small generated message: its name as field 1 when present, then its unknown fields when it has any.
struct String_14074CA20
{
    char* pData;               // 0x00
    unsigned long long nSize;  // 0x08
};

struct Unknown_14074CA20
{
    void* p0;                  // 0x00
    void* p8;                  // 0x08
};

struct Message_14074CA20
{
    void* pVtbl;                         // 0x00
    Unknown_14074CA20* pUnknown;         // 0x08
    unsigned int nHasBits;               // 0x10
    char unk0x14[0x04];
    String_14074CA20* pName;             // 0x18
};

void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730
void sub_0000000140A6CB10(Unknown_14074CA20** ppUnknown, void* pOutput);   // 0x0000000140A6CB10

// 0x000000014074CA20
void sub_000000014074CA20(Message_14074CA20* pThis, void* pOutput)
{
    if (pThis->nHasBits & 1)
        sub_0000000140A7C730(1, pThis->pName, pOutput);
    if (pThis->pUnknown && pThis->pUnknown->p8)
        sub_0000000140A6CB10(&pThis->pUnknown, pOutput);
}
