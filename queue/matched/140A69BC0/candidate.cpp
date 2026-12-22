struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned int nSize, unsigned int nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780
extern DefaultAllocator g_DefaultAllocator2;   // 0x0000000141F2E6B8
// iblis: differs alias of g_DefaultAllocator so the second inline setup recomputes its address like the original
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
extern const char g_000000014176AC98[];   // 0x000000014176AC98
struct IUnknownIface;
extern IUnknownIface* g_0000000141F25B88;   // 0x0000000141F25B88
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void* pCriticalSection);
void sub_0000000140A69BA0();   // 0x0000000140A69BA0
void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280
struct AllocTag_140A69BC0 {};
inline void* operator new(unsigned long long nSize, AllocTag_140A69BC0)
{
    IAllocator* pAllocator = GetAllocator();
    return pAllocator->Allocate((unsigned int)nSize, 0x10);
}
struct HashMap_140A69BC0
{
    unsigned long long nBucketCount;
    void* pBuckets;
    unsigned long long nSize;
    float fMaxLoadFactor;
};
inline void InitHashMap_140A69BC0(HashMap_140A69BC0* pMap)
{
    pMap->nBucketCount = 8;
    pMap->nSize = 0;
    pMap->pBuckets = nullptr;
    pMap->fMaxLoadFactor = 1.0f;
}
struct Object_140A69BC0
{
    const void* pVtbl;
    HashMap_140A69BC0 tFirst;
    void* pCriticalSection;
    HashMap_140A69BC0 tSecond;
    Object_140A69BC0()
    {
        IAllocator* pAllocator = g_pAllocator;
        pVtbl = g_000000014176AC98;
        InitHashMap_140A69BC0(&tFirst);
        if (!pAllocator)
        {
            g_DefaultAllocator2.pVtbl = g_0000000141788AB8;
            pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator2);
            g_pAllocator = pAllocator;
        }
        pCriticalSection = pAllocator->Allocate(0x28, 0x10);
        InitializeCriticalSection(pCriticalSection);
        InitHashMap_140A69BC0(&tSecond);
    }
};
// 0x0000000140A69BC0
void sub_0000000140A69BC0()
{
    AllocTag_140A69BC0 tTag;
    Object_140A69BC0* pObject = new (tTag) Object_140A69BC0();
    g_0000000141F25B88 = reinterpret_cast<IUnknownIface*>(pObject);
    sub_0000000140A6C280(sub_0000000140A69BA0);
}
