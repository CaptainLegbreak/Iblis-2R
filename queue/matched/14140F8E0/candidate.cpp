// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
#include <new>

struct Payload_1413832F0
{
    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
};
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014180C050[];   // 0x000000014180C050

// 0x000000014140F8E0
void** sub_000000014140F8E0(void** pThis, void** pWhere)
{
    pWhere[0] = g_0000000141717548;
    ((void*)new (&pWhere[1]) Payload_1413832F0(*(const Payload_1413832F0*)(&pThis[1])));
    pWhere[0] = (char*)g_000000014180C050;
    return pWhere;
}
