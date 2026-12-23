struct sub_0000000140D37640_Copy
{
    void* const* pVtbl;
    unsigned char nKind;
    unsigned char aUnknown09[7];
    unsigned char aText[0x20];
};

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014179DEA0[];   // 0x000000014179DEA0
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct sub_0000000140D37640_Source
{
    void* const* pVtbl;
    unsigned char nKind;
    unsigned char aUnknown09[7];
    const void* pData;
    unsigned long long nLength;

    sub_0000000140D37640_Copy* sub_0000000140D37640(sub_0000000140D37640_Copy* pCopy) const;
};

// 0x0000000140D37640
sub_0000000140D37640_Copy* sub_0000000140D37640_Source::sub_0000000140D37640(sub_0000000140D37640_Copy* pCopy) const
{
    pCopy->pVtbl = g_0000000141717548;
    pCopy->nKind = nKind;
    sub_000000014005CDA0((String_140035890*)pCopy->aText, (const char*)pData, nLength);
    pCopy->pVtbl = g_000000014179DEA0;
    return pCopy;
}
