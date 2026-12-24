// The virtual copy of a callable whose capture holds a value, a string and an object copied by its own copy helper.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D1D60[];   // 0x00000001416D1D60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

struct Callable_0000000141097820
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    int nValue;                  // 0x08
    const char* pText;           // 0x10
    unsigned long long nLength;  // 0x18
    char aText[0x18];            // 0x20
    unsigned long long nState;   // 0x38
};

// 0x0000000141097820
Callable_0000000141097820* sub_0000000141097820(const Callable_0000000141097820* pThis, Callable_0000000141097820* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->nValue = pThis->nValue;
    sub_000000014005CDB0((String_1400357E0*)&pWhere->pText, (const char*)pThis->pText, pThis->nLength);
    pWhere->nState = 1;
    sub_000000014006E5A0((Storage_14006E5A0*)&pWhere->nState, (Storage_14006E5A0*)&pThis->nState);
    pWhere->pVtbl = g_00000001416D1D60;
    return pWhere;
}
