extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014169F2A8[];   // 0x000000014169F2A8
unsigned long long* sub_00000001400660D0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400660D0

struct Bound_140B957B0
{
    unsigned char aFunctor[0x28];   // 0x00
    int nValue;                     // 0x28
    void* pContext;                 // 0x30

    void CopyFrom(const Bound_140B957B0& other)
    {
        ((void*)sub_00000001400660D0((unsigned long long*)aFunctor, (const unsigned long long*)other.aFunctor));
        nValue = other.nValue;
        pContext = other.pContext;
    }
};

struct Callable_140B957B0
{
    void** pVtbl;                   // 0x00
    Bound_140B957B0 tBound;          // 0x08
};

// Copies the callable into the given storage.
// 0x0000000140B957B0
Callable_140B957B0* sub_0000000140B957B0(const Callable_140B957B0* pThis, Callable_140B957B0* pWhere)
{
    const Bound_140B957B0* pFrom = &pThis->tBound;
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tBound.CopyFrom(*pFrom);
    pWhere->pVtbl = g_000000014169F2A8;
    return pWhere;
}
