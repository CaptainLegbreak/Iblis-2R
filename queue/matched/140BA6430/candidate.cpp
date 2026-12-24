#include <new>

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014169FF28[];   // 0x000000014169FF28

struct Pair_140BA6430
{
    void* p0;
    void* p8;
};

// An optional int: the value is copied only when present.
struct OptionalInt_140BA6430
{
    union
    {
        char cEmpty;
        int nValue;                 // 0x00
    };
    bool bHasValue;                 // 0x04

    OptionalInt_140BA6430(const OptionalInt_140BA6430& other)
        : bHasValue(other.bHasValue)
    {
        if (bHasValue)
            nValue = other.nValue;
    }
};

struct Bound_140BA6430
{
    Pair_140BA6430 tFirst;          // 0x00
    Pair_140BA6430 tSecond;         // 0x10
    void* pValue;                   // 0x20
    bool bFlag28;                   // 0x28
    bool bFlag29;                   // 0x29
    OptionalInt_140BA6430 tOption;  // 0x2C
    void* pContext;                 // 0x38
};

struct Callable_140BA6430
{
    void** pVtbl;                   // 0x00
    Bound_140BA6430 tBound;         // 0x08
};

typedef unsigned long long size_t;


// Copies the callable into the given storage.
// 0x0000000140BA6430
Callable_140BA6430* sub_0000000140BA6430(const Callable_140BA6430* pThis, Callable_140BA6430* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    new (&pWhere->tBound) Bound_140BA6430(pThis->tBound);
    pWhere->pVtbl = g_000000014169FF28;
    return pWhere;
}
