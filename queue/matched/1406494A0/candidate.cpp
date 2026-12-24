extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141658580[];   // 0x0000000141658580

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct sub_00000001406494A0_String
{
    char aStorage[0x20];
};

struct sub_00000001406494A0_Callable
{
    void** volatile pVtbl;
    void* pField_8;                         // 0x08
    unsigned char nField_10;                // 0x10
    const char* pData;                      // 0x18
    unsigned long long nSize;               // 0x20
};

// 0x00000001406494A0
sub_00000001406494A0_Callable* sub_00000001406494A0(const sub_00000001406494A0_Callable* pThis, sub_00000001406494A0_Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pField_8 = pThis->pField_8;
    pWhere->nField_10 = pThis->nField_10;
    sub_000000014005CDB0((String_1400357E0*)&pWhere->pData, (const char*)pThis->pData, pThis->nSize);
    pWhere->pVtbl = g_0000000141658580;
    return pWhere;
}
