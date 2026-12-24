// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
#include <new>

struct Record_1412DC320
{
    Record_1412DC320(const Record_1412DC320& other);   // 0x00000001412DC320
};
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001417119A0[];   // 0x00000001417119A0

// 0x00000001412DD650
void** sub_00000001412DD650(void** pThis, void** pWhere)
{
    pWhere[0] = g_000000014162B7F8;
    new (&pWhere[1]) Record_1412DC320(*(const Record_1412DC320*)(&pThis[1]));
    pWhere[0] = (char*)g_00000001417119A0;
    return pWhere;
}
