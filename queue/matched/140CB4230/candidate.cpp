struct sub_0000000140CB4230_Copy
{
    void* const* pVtbl;
    unsigned char nKind;
    unsigned char aUnknown09[7];
    unsigned char aText[0x20];
};

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416B08E8[];   // 0x00000001416B08E8
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct sub_0000000140CB4230_Source
{
    void* const* pVtbl;
    unsigned char nKind;
    unsigned char aUnknown09[7];
    const void* pData;
    unsigned long long nLength;

    sub_0000000140CB4230_Copy* sub_0000000140CB4230(sub_0000000140CB4230_Copy* pCopy) const;
};

// 0x0000000140CB4230
sub_0000000140CB4230_Copy* sub_0000000140CB4230_Source::sub_0000000140CB4230(sub_0000000140CB4230_Copy* pCopy) const
{
    pCopy->pVtbl = g_000000014162B7F8;
    pCopy->nKind = nKind;
    sub_000000014005CDB0((String_1400357E0*)pCopy->aText, (const char*)pData, nLength);
    pCopy->pVtbl = g_00000001416B08E8;
    return pCopy;
}
