// Ported by tools/clone_port.py from the verified 0x000000014007E810 (sub_000000014007E810): the same code once relocations are masked.
// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
#include <new>

struct Payload_1412F4B00
{
    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
};
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014171A938[];   // 0x000000014171A938

// 0x0000000141354E90
void** sub_0000000141354E90(void** pThis, void** pWhere)
{
    pWhere[0] = g_000000014162B7F8;
    ((void*)new (&pWhere[1]) Payload_1412F4B00(*(const Payload_1412F4B00*)(&pThis[1])));
    pWhere[0] = g_000000014171A938;
    return pWhere;
}
