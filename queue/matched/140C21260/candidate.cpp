extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014178D468[];   // 0x000000014178D468
unsigned long long* sub_000000014006B8F0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014006B8F0

struct Bound_140C21260
{
    unsigned char aFunctor[0x28];   // 0x00
    void* pContext;                 // 0x28

    void CopyFrom(const Bound_140C21260& other)
    {
        ((void*)sub_000000014006B8F0((unsigned long long*)aFunctor, (const unsigned long long*)other.aFunctor));
        pContext = other.pContext;
    }
};

struct Callable_140C21260
{
    void** pVtbl;           // 0x00
    Bound_140C21260 tBound;        // 0x08
};

// Copies the callable into the given storage.
// 0x0000000140C21260
Callable_140C21260* sub_0000000140C21260(const Callable_140C21260* pThis, Callable_140C21260* pWhere)
{
    const Bound_140C21260* pFrom = &pThis->tBound;
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tBound.CopyFrom(*pFrom);
    pWhere->pVtbl = g_000000014178D468;
    return pWhere;
}
