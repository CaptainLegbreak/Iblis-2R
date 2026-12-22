// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
#include <new>

struct Capture_14008E6C0
{
    void* pContext;
    unsigned char nFirst;
    unsigned char nSecond;
    unsigned char aTail[1];
};
struct Payload_1413832F0
{
    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
};
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141718C78[];   // 0x0000000141718C78

// 0x000000014008E6C0
void** sub_000000014008E6C0(void** pThis, void** pWhere)
{
    pWhere[0] = g_0000000141717548;
    Capture_14008E6C0* pTo = (Capture_14008E6C0*)&pWhere[1];
    const Capture_14008E6C0* pFrom = (const Capture_14008E6C0*)&pThis[1];
    pTo->pContext = pFrom->pContext;
    pTo->nFirst = pFrom->nFirst;
    pTo->nSecond = pFrom->nSecond;
    ((void*)new (&pWhere[3]) Payload_1413832F0(*(const Payload_1413832F0*)(&pThis[3])));
    pWhere[0] = g_0000000141718C78;
    return pWhere;
}
