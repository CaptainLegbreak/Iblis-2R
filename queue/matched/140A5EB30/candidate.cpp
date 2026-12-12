inline void* operator new(size_t, void* pWhere) noexcept { return pWhere; }
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014176A318[];   // 0x000000014176A318
struct Capture_140A5EB30 { unsigned long long aValues[9]; };
struct FuncImpl_140A5EB30 { const void* pVtable; Capture_140A5EB30 tCapture; };
// 0x0000000140A5EB30
FuncImpl_140A5EB30* sub_0000000140A5EB30(const FuncImpl_140A5EB30* pThis, FuncImpl_140A5EB30* pWhere)
{
    pWhere->pVtable = g_0000000141717548;
    new (&pWhere->tCapture) Capture_140A5EB30(pThis->tCapture);
    pWhere->pVtable = g_000000014176A318;
    return pWhere;
}
