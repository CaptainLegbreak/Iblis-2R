inline void* operator new(size_t, void* pWhere) noexcept { return pWhere; }
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014178E190[];   // 0x000000014178E190
void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
struct Text_140C2D9E0
{
    const char* pData;
    unsigned long long nSize;
    Text_140C2D9E0(const Text_140C2D9E0& other) { sub_000000014005CDA0(this, other.pData, other.nSize); }
};
struct Capture_140C2D9E0 { void* pObject; Text_140C2D9E0 tText; };
struct FuncImpl_140C2D9E0 { const void* pVtable; Capture_140C2D9E0 tCapture; };
// 0x0000000140C2D9E0
FuncImpl_140C2D9E0* sub_0000000140C2D9E0(const FuncImpl_140C2D9E0* pThis, FuncImpl_140C2D9E0* pWhere)
{
    pWhere->pVtable = g_0000000141717548;
    new (&pWhere->tCapture) Capture_140C2D9E0(pThis->tCapture);
    pWhere->pVtable = g_000000014178E190;
    return pWhere;
}
