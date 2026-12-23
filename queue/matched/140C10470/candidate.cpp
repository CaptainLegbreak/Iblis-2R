extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014178C768[];   // 0x000000014178C768
unsigned long long* sub_000000014006B8F0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014006B8F0

struct Bound_140C10470
{
    unsigned char aFunctor[0x28];   // 0x00
    int nValue;                     // 0x28
    void* pContext;                 // 0x30

    void CopyFrom(const Bound_140C10470& other)
    {
        ((void*)sub_000000014006B8F0((unsigned long long*)aFunctor, (const unsigned long long*)other.aFunctor));
        nValue = other.nValue;
        pContext = other.pContext;
    }
};

struct Callable_140C10470
{
    void** pVtbl;                   // 0x00
    Bound_140C10470 tBound;          // 0x08
};

// Copies the callable into the given storage.
// 0x0000000140C10470
Callable_140C10470* sub_0000000140C10470(const Callable_140C10470* pThis, Callable_140C10470* pWhere)
{
    const Bound_140C10470* pFrom = &pThis->tBound;
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tBound.CopyFrom(*pFrom);
    pWhere->pVtbl = g_000000014178C768;
    return pWhere;
}
