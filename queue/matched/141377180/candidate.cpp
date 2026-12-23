// Copy-constructs the callable into pWhere: the base constructor sets the base vtable (0x141717548), the first capture
// is copied, the captured text is copied from its data and size, then the derived vtable is installed.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417FF898[];   // 0x00000001417FF898

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Callable_141377180
{
    void** pVtbl;                           // 0x00
    void* pTarget;                          // 0x08
    const char* pData;                      // 0x10
    unsigned long long nSize;               // 0x18
};

// 0x0000000141377180
Callable_141377180* sub_0000000141377180(const Callable_141377180* pThis, Callable_141377180* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pTarget = pThis->pTarget;
    sub_000000014005CDA0((String_140035890*)&pWhere->pData, (const char*)pThis->pData, pThis->nSize);
    pWhere->pVtbl = g_00000001417FF898;
    return pWhere;
}
