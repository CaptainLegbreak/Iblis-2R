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

struct Message_14081AB50
{
    void* pVtbl;                         // 0x00
    Unknown_14074CA20* pUnknown;         // 0x08
    unsigned char bHasName : 1;           // 0x10
    unsigned char bHasFlag : 1;
    char unk0x14[0x04];
    String_14074CA20* pName;             // 0x18
    bool bFlag;                          // 0x20
};

void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730
void sub_0000000140A6CB10(Unknown_14074CA20** ppUnknown, void* pOutput);   // 0x0000000140A6CB10

void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30

// Writes a small generated message: its name as field 1 and a flag as field 2 when present, then its unknown fields.
// 0x000000014081AB50
void sub_000000014081AB50(Message_14081AB50* pThis, void* pOutput)
{
    if (pThis->bHasName)
        sub_0000000140A7C730(1, pThis->pName, pOutput);
    if (pThis->bHasFlag)
    {
        const bool bFlag = pThis->bFlag;
        sub_0000000140A6BA30(pOutput, 0x10);
        sub_0000000140A6BA30(pOutput, bFlag ? 1 : 0);
    }
    if (pThis->pUnknown && pThis->pUnknown->p8)
        sub_0000000140A6CB10(&pThis->pUnknown, pOutput);
}
