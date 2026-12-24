#include <new>

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014167C248[];   // 0x000000014167C248
struct Capture_1409E9A60 { unsigned long long aValues[9]; };
struct FuncImpl_1409E9A60 { const void* pVtable; Capture_1409E9A60 tCapture; };
// 0x00000001409E9A60
FuncImpl_1409E9A60* sub_00000001409E9A60(const FuncImpl_1409E9A60* pThis, FuncImpl_1409E9A60* pWhere)
{
    pWhere->pVtable = g_000000014162B7F8;
    new (&pWhere->tCapture) Capture_1409E9A60(pThis->tCapture);
    pWhere->pVtable = g_000000014167C248;
    return pWhere;
}
