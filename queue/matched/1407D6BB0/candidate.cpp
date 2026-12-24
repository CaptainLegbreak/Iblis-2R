// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
#include <new>

struct Object_14053F4E0
{
    Object_14053F4E0(const Object_14053F4E0& other);   // 0x000000014053F4E0
};
extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern char g_000000014166BD08[];   // 0x000000014166BD08

// 0x00000001407D6BB0
void** sub_00000001407D6BB0(void** pThis, void** pWhere)
{
    pWhere[0] = (char*)g_000000014162BCF0;
    new (&pWhere[1]) Object_14053F4E0(*(const Object_14053F4E0*)(&pThis[1]));
    pWhere[0] = g_000000014166BD08;
    return pWhere;
}
