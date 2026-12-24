// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
#include <new>

struct Capture_14007EC40
{
    void* pContext;
    unsigned char nFirst;
    unsigned char nSecond;
    unsigned char aTail[1];
};
struct Payload_1412F4B00
{
    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
};
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014162CCE0[];   // 0x000000014162CCE0

// 0x000000014007EC40
void** sub_000000014007EC40(void** pThis, void** pWhere)
{
    pWhere[0] = g_000000014162B7F8;
    Capture_14007EC40* pTo = (Capture_14007EC40*)&pWhere[1];
    const Capture_14007EC40* pFrom = (const Capture_14007EC40*)&pThis[1];
    pTo->pContext = pFrom->pContext;
    pTo->nFirst = pFrom->nFirst;
    pTo->nSecond = pFrom->nSecond;
    ((void*)new (&pWhere[3]) Payload_1412F4B00(*(const Payload_1412F4B00*)(&pThis[3])));
    pWhere[0] = g_000000014162CCE0;
    return pWhere;
}
