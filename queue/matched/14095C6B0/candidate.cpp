// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
#include <new>

struct Object_0000000140940200
{
    Object_0000000140940200(Object_0000000140940200* pFrom);   // 0x0000000140940200
};
extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern char g_0000000141674878[];   // 0x0000000141674878

// 0x000000014095C6B0
void** sub_000000014095C6B0(void** pThis, void** pWhere)
{
    pWhere[0] = (char*)g_000000014162BCF0;
    new (&pWhere[1]) Object_0000000140940200((Object_0000000140940200*)&pThis[1]);
    pWhere[0] = g_0000000141674878;
    return pWhere;
}
