// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
#include <new>

struct Value_140C054F0
{
    Value_140C054F0(const Value_140C054F0& other);   // 0x0000000140C054F0
};
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A5058[];   // 0x00000001416A5058

// 0x0000000140C056D0
void** sub_0000000140C056D0(void** pThis, void** pWhere)
{
    pWhere[0] = g_000000014162B7F8;
    ((void*)new (&pWhere[1]) Value_140C054F0(*(const Value_140C054F0*)(&pThis[1])));
    pWhere[0] = (char*)g_00000001416A5058;
    return pWhere;
}
