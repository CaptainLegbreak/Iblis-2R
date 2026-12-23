extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417FFC38[];   // 0x00000001417FFC38

struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

struct Pair_1413844C0
{
    void* p0;                               // 0x00
    void* p8;                               // 0x08
};

__forceinline void MovePair_1413844C0(Pair_1413844C0* pTo, Pair_1413844C0* pFrom)
{
    pTo->p0 = pFrom->p0;
    pTo->p8 = pFrom->p8;
    pFrom->p0 = 0;
    pFrom->p8 = 0;
}

struct Source_1413844C0
{
    Pair_1413844C0 tFirst;                  // 0x00
    Pair_1413844C0 tSecond;                 // 0x10
    unsigned long long nValue;              // 0x20
};

struct Callable_1413844C0
{
    void** pVtbl;                           // 0x00
    Pair_1413844C0 tFirst;                  // 0x08
    Pair_1413844C0 tSecond;                 // 0x18
    unsigned long long nValue;              // 0x28
};

// Builds the callable from its bound arguments, taking over the two owned pairs (left empty in the source) and copying
// the value.
// 0x00000001413844C0
Callable_1413844C0* sub_00000001413844C0(Callable_1413844C0* pWhere, Source_1413844C0* pSource)
{
    pWhere->pVtbl = g_0000000141717548;
    MovePair_1413844C0(&pWhere->tFirst, &pSource->tFirst);
    MovePair_1413844C0(&pWhere->tSecond, &pSource->tSecond);
    unsigned long long* pValue = &pWhere->nValue;
    *pValue = 1;
    sub_00000001400781C0((Storage_1400781C0*)pValue, (Storage_1400781C0*)&pSource->nValue);
    pWhere->pVtbl = g_00000001417FFC38;
    return pWhere;
}
