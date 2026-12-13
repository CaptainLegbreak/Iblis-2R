// The virtual copy of a callable whose capture holds a value, a string and an object copied by its own copy helper.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BF250[];   // 0x00000001417BF250

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
void sub_00000001400781C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400781C0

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
    sub_000000014005CDA0(&pWhere->pText, pThis->pText, pThis->nLength);
    pWhere->nState = 1;
    sub_00000001400781C0(&pWhere->nState, &pThis->nState);
    pWhere->pVtbl = g_00000001417BF250;
    return pWhere;
}
