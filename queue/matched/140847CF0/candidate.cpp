// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
#include <new>

struct Object_1405ADE10
{
    Object_1405ADE10(const Object_1405ADE10& other);   // 0x00000001405ADE10
};
extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
extern char g_0000000141758ED0[];   // 0x0000000141758ED0

// 0x0000000140847CF0
void** sub_0000000140847CF0(void** pThis, void** pWhere)
{
    pWhere[0] = (char*)g_0000000141717B20;
    new (&pWhere[1]) Object_1405ADE10(*(const Object_1405ADE10*)(&pThis[1]));
    pWhere[0] = g_0000000141758ED0;
    return pWhere;
}
