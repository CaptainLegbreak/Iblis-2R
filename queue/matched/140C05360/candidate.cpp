// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
#include <new>

struct Payload_1412F4B00
{
    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
};
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern char g_00000001416A4E90[];   // 0x00000001416A4E90

// 0x0000000140C05360
void** sub_0000000140C05360(void** pThis, void** pWhere)
{
    pWhere[0] = g_000000014162B7F8;
    ((void*)new (&pWhere[1]) Payload_1412F4B00(*(const Payload_1412F4B00*)(&pThis[1])));
    pWhere[0] = g_00000001416A4E90;
    return pWhere;
}
