inline void* operator new(size_t, void* pWhere) noexcept { return pWhere; }
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141769378[];   // 0x0000000141769378
struct Capture_140A5C750 { unsigned long long aValues[9]; };
struct FuncImpl_140A5C750 { const void* pVtable; Capture_140A5C750 tCapture; };
// 0x0000000140A5C750
FuncImpl_140A5C750* sub_0000000140A5C750(const FuncImpl_140A5C750* pThis, FuncImpl_140A5C750* pWhere)
{
    pWhere->pVtable = g_0000000141717548;
    new (&pWhere->tCapture) Capture_140A5C750(pThis->tCapture);
    pWhere->pVtable = g_0000000141769378;
    return pWhere;
}
