extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014169FF68[];   // 0x000000014169FF68
unsigned long long* sub_00000001400660D0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400660D0

struct Bound_140BA6820
{
    unsigned char aFunctor[0x28];   // 0x00
    void* pContext;                 // 0x28

    void CopyFrom(const Bound_140BA6820& other)
    {
        ((void*)sub_00000001400660D0((unsigned long long*)aFunctor, (const unsigned long long*)other.aFunctor));
        pContext = other.pContext;
    }
};

struct Callable_140BA6820
{
    void** pVtbl;           // 0x00
    Bound_140BA6820 tBound;        // 0x08
};

// Copies the callable into the given storage.
// 0x0000000140BA6820
Callable_140BA6820* sub_0000000140BA6820(const Callable_140BA6820* pThis, Callable_140BA6820* pWhere)
{
    const Bound_140BA6820* pFrom = &pThis->tBound;
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tBound.CopyFrom(*pFrom);
    pWhere->pVtbl = g_000000014169FF68;
    return pWhere;
}
