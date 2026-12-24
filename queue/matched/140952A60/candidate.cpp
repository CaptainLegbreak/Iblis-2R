// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
#include <new>

struct Object_0000000140940200
{
    Object_0000000140940200(Object_0000000140940200* pFrom);   // 0x0000000140940200
};
extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern char g_00000001416744F0[];   // 0x00000001416744F0

// 0x0000000140952A60
void** sub_0000000140952A60(void** pThis, void** pWhere)
{
    pWhere[0] = (char*)g_000000014162BCF0;
    new (&pWhere[1]) Object_0000000140940200((Object_0000000140940200*)&pThis[1]);
    pWhere[0] = g_00000001416744F0;
    return pWhere;
}
