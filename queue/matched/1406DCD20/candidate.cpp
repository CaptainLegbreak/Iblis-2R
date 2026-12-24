// Writes a small generated message: its name as field 1 when present, then its unknown fields when it has any.
struct String_1406DCD20
{
    char* pData;               // 0x00
    unsigned long long nSize;  // 0x08
};

struct Unknown_1406DCD20
{
    void* p0;                  // 0x00
    void* p8;                  // 0x08
};

struct Message_1406DCD20
{
    void* pVtbl;                         // 0x00
    Unknown_1406DCD20* pUnknown;         // 0x08
    unsigned int nHasBits;               // 0x10
    char unk0x14[0x04];
    String_1406DCD20* pName;             // 0x18
};

void sub_0000000140A02A20(int nField, const String_1406DCD20* pValue, void* pOutput);   // 0x0000000140A02A20
void Forward(Unknown_1406DCD20** ppUnknown, void* pOutput);   // 0x00000001409F2E00

// 0x00000001406DCD20
void sub_00000001406DCD20(Message_1406DCD20* pThis, void* pOutput)
{
    if (pThis->nHasBits & 1)
        sub_0000000140A02A20(1, pThis->pName, pOutput);
    if (pThis->pUnknown && pThis->pUnknown->p8)
        Forward(&pThis->pUnknown, pOutput);
}
