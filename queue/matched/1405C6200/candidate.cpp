// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
#include <new>

struct Object_1405ACA50
{
    Object_1405ACA50(const Object_1405ACA50& other);   // 0x00000001405ACA50
};
extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
extern char g_00000001417391E8[];   // 0x00000001417391E8

// 0x00000001405C6200
void** sub_00000001405C6200(void** pThis, void** pWhere)
{
    pWhere[0] = (char*)g_0000000141717B20;
    new (&pWhere[1]) Object_1405ACA50(*(const Object_1405ACA50*)(&pThis[1]));
    pWhere[0] = g_00000001417391E8;
    return pWhere;
}
