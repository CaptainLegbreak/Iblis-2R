// The virtual copy of a callable whose capture holds a value, a text and an object copied by its own copy helper.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BF250[];   // 0x00000001417BF250

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

struct Callable_000000014111BEB0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    int nValue;                             // 0x08
    const char* pData;                      // 0x10
    unsigned long long nSize;               // 0x18
    char aText20[0x38 - 0x20];
    unsigned long long nObject;             // 0x38, copied by its own helper
};

// 0x000000014111BEB0
Callable_000000014111BEB0* sub_000000014111BEB0(const Callable_000000014111BEB0* pThis, Callable_000000014111BEB0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->nValue = pThis->nValue;
    sub_000000014005CDA0((String_140035890*)&pWhere->pData, (const char*)pThis->pData, pThis->nSize);
    pWhere->nObject = 1;
    sub_000000014008F8C0(&pWhere->nObject, &pThis->nObject);
    pWhere->pVtbl = g_00000001417BF250;
    return pWhere;
}
