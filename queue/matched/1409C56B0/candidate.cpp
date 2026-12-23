// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
#include <new>

struct Object_00000001409B2E50
{
    Object_00000001409B2E50(Object_00000001409B2E50* pFrom);   // 0x00000001409B2E50
};
extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
extern char g_0000000141761718[];   // 0x0000000141761718

// 0x00000001409C56B0
void** sub_00000001409C56B0(void** pThis, void** pWhere)
{
    pWhere[0] = (char*)g_0000000141717B20;
    new (&pWhere[1]) Object_00000001409B2E50((Object_00000001409B2E50*)&pThis[1]);
    pWhere[0] = g_0000000141761718;
    return pWhere;
}
