// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
#include <new>

struct Value_140C80E20
{
    Value_140C80E20(const Value_140C80E20& other);   // 0x0000000140C80E20
};
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417929D8[];   // 0x00000001417929D8

// 0x0000000140C81000
void** sub_0000000140C81000(void** pThis, void** pWhere)
{
    pWhere[0] = g_0000000141717548;
    ((void*)new (&pWhere[1]) Value_140C80E20(*(const Value_140C80E20*)(&pThis[1])));
    pWhere[0] = (char*)g_00000001417929D8;
    return pWhere;
}
