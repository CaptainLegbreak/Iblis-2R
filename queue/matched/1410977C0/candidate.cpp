// The virtual copy of a callable whose capture holds a value, a text and an object copied by its own copy helper.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D1D60[];   // 0x00000001416D1D60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

struct Callable_00000001410977C0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    int nValue;                             // 0x08
    const char* pData;                      // 0x10
    unsigned long long nSize;               // 0x18
    char aText20[0x38 - 0x20];
    unsigned long long nObject;             // 0x38, copied by its own helper
};

// 0x00000001410977C0
Callable_00000001410977C0* sub_00000001410977C0(const Callable_00000001410977C0* pThis, Callable_00000001410977C0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->nValue = pThis->nValue;
    sub_000000014005CDB0((String_1400357E0*)&pWhere->pData, (const char*)pThis->pData, pThis->nSize);
    pWhere->nObject = 1;
    sub_000000014007FF80(&pWhere->nObject, &pThis->nObject);
    pWhere->pVtbl = g_00000001416D1D60;
    return pWhere;
}
