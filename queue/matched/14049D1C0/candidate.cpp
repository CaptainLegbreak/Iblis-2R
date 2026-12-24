extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014164ABB0[];   // 0x000000014164ABB0

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct sub_000000014049D1C0_String
{
    char aStorage[0x20];
};

struct sub_000000014049D1C0_Callable
{
    void** volatile pVtbl;
    unsigned char nField_8;                 // 0x08
    void* pField_10;                        // 0x10
    const char* pData;                      // 0x18
    unsigned long long nSize;               // 0x20
};

// 0x000000014049D1C0
sub_000000014049D1C0_Callable* sub_000000014049D1C0(const sub_000000014049D1C0_Callable* pThis, sub_000000014049D1C0_Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->nField_8 = pThis->nField_8;
    pWhere->pField_10 = pThis->pField_10;
    sub_000000014005CDB0((String_1400357E0*)&pWhere->pData, (const char*)pThis->pData, pThis->nSize);
    pWhere->pVtbl = g_000000014164ABB0;
    return pWhere;
}
