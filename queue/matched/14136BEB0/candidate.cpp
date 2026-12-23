// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
#include <new>

struct Record_14136ACE0
{
    Record_14136ACE0(const Record_14136ACE0& other);   // 0x000000014136ACE0
};
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417FEE90[];   // 0x00000001417FEE90

// 0x000000014136BEB0
void** sub_000000014136BEB0(void** pThis, void** pWhere)
{
    pWhere[0] = g_0000000141717548;
    new (&pWhere[1]) Record_14136ACE0(*(const Record_14136ACE0*)(&pThis[1]));
    pWhere[0] = (char*)g_00000001417FEE90;
    return pWhere;
}
