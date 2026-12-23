// The virtual copy of a callable whose capture holds a value, a string and an object copied by its own copy helper.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BF250[];   // 0x00000001417BF250

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

struct Callable_000000014111BF10
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    int nValue;                  // 0x08
    const char* pText;           // 0x10
    unsigned long long nLength;  // 0x18
    char aText[0x18];            // 0x20
    unsigned long long nState;   // 0x38
};

// 0x000000014111BF10
Callable_000000014111BF10* sub_000000014111BF10(const Callable_000000014111BF10* pThis, Callable_000000014111BF10* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->nValue = pThis->nValue;
    sub_000000014005CDA0((String_140035890*)&pWhere->pText, (const char*)pThis->pText, pThis->nLength);
    pWhere->nState = 1;
    sub_00000001400781C0((Storage_1400781C0*)&pWhere->nState, (Storage_1400781C0*)&pThis->nState);
    pWhere->pVtbl = g_00000001417BF250;
    return pWhere;
}
