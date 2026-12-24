struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct D2BucketTable;
void Member_14006EFD0(D2BucketTable* pTable);   // 0x0000000140077120

struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION* lpCriticalSection);

extern const char g_000000014167DCF8[];   // 0x000000014167DCF8
extern const char g_000000014167DCE0[];   // 0x000000014167DCE0

struct Object_1409EFFB0
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x20];
    CRITICAL_SECTION* pCriticalSection;     // 0x28
    char a30[1];                            // 0x30
};

// Scalar deleting destructor: destroys the member at 0x30, deletes the critical section pointer at 0x28, destroys
// the member at 0x08, then frees the object when bit 0 of the flags is set.
// 0x00000001409EFFB0
Object_1409EFFB0* sub_00000001409EFFB0(Object_1409EFFB0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_000000014167DCF8;
    Member_14006EFD0(reinterpret_cast<D2BucketTable*>(pThis->a30));
    DeleteCriticalSection(pThis->pCriticalSection);
    CRITICAL_SECTION* pCritical = pThis->pCriticalSection;
    IAllocator* pAllocator = GetAllocator();
    if (pCritical)
        pAllocator->Free(pCritical);
    Member_14006EFD0(reinterpret_cast<D2BucketTable*>(reinterpret_cast<char*>(pThis) + 8));
    pThis->pVtbl = g_000000014167DCE0;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
