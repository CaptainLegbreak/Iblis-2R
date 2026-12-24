extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001417134B0[];   // 0x00000001417134B0

struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

struct Pair_1412F5CD0
{
    void* p0;                               // 0x00
    void* p8;                               // 0x08
};

__forceinline void MovePair_1412F5CD0(Pair_1412F5CD0* pTo, Pair_1412F5CD0* pFrom)
{
    pTo->p0 = pFrom->p0;
    pTo->p8 = pFrom->p8;
    pFrom->p0 = 0;
    pFrom->p8 = 0;
}

struct Source_1412F5CD0
{
    Pair_1412F5CD0 tFirst;                  // 0x00
    Pair_1412F5CD0 tSecond;                 // 0x10
    unsigned long long nValue;              // 0x20
};

struct Callable_1412F5CD0
{
    void** pVtbl;                           // 0x00
    Pair_1412F5CD0 tFirst;                  // 0x08
    Pair_1412F5CD0 tSecond;                 // 0x18
    unsigned long long nValue;              // 0x28
};

// Builds the callable from its bound arguments, taking over the two owned pairs (left empty in the source) and copying
// the value.
// 0x00000001412F5CD0
Callable_1412F5CD0* sub_00000001412F5CD0(Callable_1412F5CD0* pWhere, Source_1412F5CD0* pSource)
{
    pWhere->pVtbl = g_000000014162B7F8;
    MovePair_1412F5CD0(&pWhere->tFirst, &pSource->tFirst);
    MovePair_1412F5CD0(&pWhere->tSecond, &pSource->tSecond);
    unsigned long long* pValue = &pWhere->nValue;
    *pValue = 1;
    sub_000000014006E5A0((Storage_14006E5A0*)pValue, (Storage_14006E5A0*)&pSource->nValue);
    pWhere->pVtbl = g_00000001417134B0;
    return pWhere;
}
