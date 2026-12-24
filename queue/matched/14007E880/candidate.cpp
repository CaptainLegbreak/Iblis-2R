// Copy-constructs the callable into pWhere: the base constructor sets the base vtable (0x14162B7F8), the captures are
// copied (the last one by its own copy constructor), then the derived vtable is installed.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014162CCA8[];   // 0x000000014162CCA8

unsigned long long* sub_00000001400660D0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400660D0

struct Callable_14007E880
{
    void** pVtbl;                           // 0x00
    unsigned char bFlag;                    // 0x08
    void* pTarget;                          // 0x10
    unsigned long long aMember[1];          // 0x18
};

// 0x000000014007E880
Callable_14007E880* sub_000000014007E880(const Callable_14007E880* pThis, Callable_14007E880* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->bFlag = pThis->bFlag;
    pWhere->pTarget = pThis->pTarget;
    sub_00000001400660D0((unsigned long long*)pWhere->aMember, (const unsigned long long*)pThis->aMember);
    pWhere->pVtbl = g_000000014162CCA8;
    return pWhere;
}
