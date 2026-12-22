// Copy-constructs the callable into pWhere: the base constructor sets the base vtable (0x141717548), the captures are
// copied (the last one by its own copy constructor), then the derived vtable is installed.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141718D40[];   // 0x0000000141718D40

unsigned long long* sub_000000014006B8F0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014006B8F0

struct Callable_14008E300
{
    void** pVtbl;                           // 0x00
    unsigned char bFlag;                    // 0x08
    void* pTarget;                          // 0x10
    unsigned long long aMember[1];          // 0x18
};

// 0x000000014008E300
Callable_14008E300* sub_000000014008E300(const Callable_14008E300* pThis, Callable_14008E300* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->bFlag = pThis->bFlag;
    pWhere->pTarget = pThis->pTarget;
    sub_000000014006B8F0((unsigned long long*)pWhere->aMember, (const unsigned long long*)pThis->aMember);
    pWhere->pVtbl = g_0000000141718D40;
    return pWhere;
}
