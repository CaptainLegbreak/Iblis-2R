struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_0000000140CAF870
{
    const char* pData;                // 0x00
    unsigned long long nSize;         // 0x08
    char unk0x10[0x28 - 0x10];
};

struct Record_0000000140CAF870
{
    String_0000000140CAF870 tName;    // 0x00
    int n28;                          // 0x28
    unsigned char n2C;                // 0x2C
    char unk0x2D;
    unsigned short n2E;               // 0x2E
    unsigned char nOptional;          // 0x30
    bool bHasOptional;                // 0x31
    char unk0x32[0x38 - 0x32];
    String_0000000140CAF870 tText;    // 0x38
    unsigned long long n60;           // 0x60
    unsigned long long n68;           // 0x68
    unsigned char n70;                // 0x70
};

// Copy assignment: strings by value, the optional byte only when the source has one.
// 0x0000000140CAF870
Record_0000000140CAF870* sub_0000000140CAF870(Record_0000000140CAF870* pThis, const Record_0000000140CAF870* pOther)
{
    sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(&pThis->tName), pOther->tName.pData, pOther->tName.nSize);
    pThis->n28 = pOther->n28;
    pThis->n2C = pOther->n2C;
    pThis->n2E = pOther->n2E;
    bool bHas = pOther->bHasOptional;
    pThis->bHasOptional = bHas;
    if (bHas)
        pThis->nOptional = pOther->nOptional;
    sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(&pThis->tText), pOther->tText.pData, pOther->tText.nSize);
    pThis->n60 = pOther->n60;
    pThis->n68 = pOther->n68;
    pThis->n70 = pOther->n70;
    return pThis;
}
