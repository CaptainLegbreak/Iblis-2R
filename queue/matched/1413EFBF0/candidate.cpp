// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
#include <new>

struct Payload_1413832F0
{
    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
};
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141808ED8[];   // 0x0000000141808ED8

// 0x00000001413EFBF0
void** sub_00000001413EFBF0(void** pThis, void** pWhere)
{
    pWhere[0] = g_0000000141717548;
    ((void*)new (&pWhere[1]) Payload_1413832F0(*(const Payload_1413832F0*)(&pThis[1])));
    pWhere[0] = (char*)g_0000000141808ED8;
    return pWhere;
}
