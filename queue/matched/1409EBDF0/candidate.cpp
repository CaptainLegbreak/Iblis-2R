#include <new>

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014167D118[];   // 0x000000014167D118
struct Capture_1409EBDF0 { unsigned long long aValues[9]; };
struct FuncImpl_1409EBDF0 { const void* pVtable; Capture_1409EBDF0 tCapture; };
// 0x00000001409EBDF0
FuncImpl_1409EBDF0* sub_00000001409EBDF0(const FuncImpl_1409EBDF0* pThis, FuncImpl_1409EBDF0* pWhere)
{
    pWhere->pVtable = g_000000014162B7F8;
    new (&pWhere->tCapture) Capture_1409EBDF0(pThis->tCapture);
    pWhere->pVtable = g_000000014167D118;
    return pWhere;
}
