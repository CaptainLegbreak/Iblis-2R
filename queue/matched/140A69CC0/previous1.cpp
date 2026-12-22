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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct D2BucketTable;
void Member_140079D20(D2BucketTable* pTable);   // 0x0000000140085E30

struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION* lpCriticalSection);

extern const char g_000000014176AC98[];   // 0x000000014176AC98
extern const char g_000000014176AC80[];   // 0x000000014176AC80

struct Object_140A69CC0
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x20];
    CRITICAL_SECTION* pCriticalSection;     // 0x28
    char a30[1];                            // 0x30
};

// Scalar deleting destructor: destroys the member at 0x30, deletes the critical section pointer at 0x28, destroys
// the member at 0x08, then frees the object when bit 0 of the flags is set.
// 0x0000000140A69CC0
Object_140A69CC0* sub_0000000140A69CC0(Object_140A69CC0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_000000014176AC98;
    Member_140079D20(reinterpret_cast<D2BucketTable*>(pThis->a30));
    DeleteCriticalSection(pThis->pCriticalSection);
    CRITICAL_SECTION* pCritical = pThis->pCriticalSection;
    IAllocator* pAllocator = GetAllocator();
    if (pCritical)
        pAllocator->Free(pCritical);
    Member_140079D20(reinterpret_cast<D2BucketTable*>(reinterpret_cast<char*>(pThis) + 8));
    pThis->pVtbl = g_000000014176AC80;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
