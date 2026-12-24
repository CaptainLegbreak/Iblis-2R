// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
#include <new>

struct Object_14053E120
{
    Object_14053E120(const Object_14053E120& other);   // 0x000000014053E120
};
extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern char g_000000014164C610[];   // 0x000000014164C610

// 0x0000000140557650
void** sub_0000000140557650(void** pThis, void** pWhere)
{
    pWhere[0] = (char*)g_000000014162BCF0;
    new (&pWhere[1]) Object_14053E120(*(const Object_14053E120*)(&pThis[1]));
    pWhere[0] = g_000000014164C610;
    return pWhere;
}
