// Copy-constructs the callable into pWhere: the base constructor sets the base vtable (0x141717548), the captures are
// copied (the last one by its own copy constructor), then the derived vtable is installed.
#include <new>

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141718D40[];   // 0x0000000141718D40

struct Payload_1413832F0
{
    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
};

struct Callable_14008E350
{
    void** pVtbl;                           // 0x00
    unsigned char bFlag;                    // 0x08
    void* pTarget;                          // 0x10
    unsigned long long aMember[1];          // 0x18
};

// 0x000000014008E350
Callable_14008E350* sub_000000014008E350(const Callable_14008E350* pThis, Callable_14008E350* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->bFlag = pThis->bFlag;
    pWhere->pTarget = pThis->pTarget;
    new (pWhere->aMember) Payload_1413832F0(*(const Payload_1413832F0*)pThis->aMember);
    pWhere->pVtbl = g_0000000141718D40;
    return pWhere;
}
