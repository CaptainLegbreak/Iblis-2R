// Copy-constructs the callable into pWhere: the base constructor sets the base vtable (0x14162B7F8), the captures are
// copied (the last one by its own copy constructor), then the derived vtable is installed.
#include <new>

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014162CCA8[];   // 0x000000014162CCA8

struct Payload_1412F4B00
{
    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
};

struct Callable_14007E8D0
{
    void** pVtbl;                           // 0x00
    unsigned char bFlag;                    // 0x08
    void* pTarget;                          // 0x10
    unsigned long long aMember[1];          // 0x18
};

// 0x000000014007E8D0
Callable_14007E8D0* sub_000000014007E8D0(const Callable_14007E8D0* pThis, Callable_14007E8D0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->bFlag = pThis->bFlag;
    pWhere->pTarget = pThis->pTarget;
    new (pWhere->aMember) Payload_1412F4B00(*(const Payload_1412F4B00*)pThis->aMember);
    pWhere->pVtbl = g_000000014162CCA8;
    return pWhere;
}
