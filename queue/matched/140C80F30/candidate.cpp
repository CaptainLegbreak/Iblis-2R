// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
#include <new>

struct Value_140C80D50
{
    Value_140C80D50(const Value_140C80D50& other);   // 0x0000000140C80D50
};
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141792A08[];   // 0x0000000141792A08

// 0x0000000140C80F30
void** sub_0000000140C80F30(void** pThis, void** pWhere)
{
    pWhere[0] = g_0000000141717548;
    ((void*)new (&pWhere[1]) Value_140C80D50(*(const Value_140C80D50*)(&pThis[1])));
    pWhere[0] = g_0000000141792A08;
    return pWhere;
}
