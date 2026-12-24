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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
extern DefaultAllocator g_DefaultAllocator2;   // 0x0000000141E3F448
// iblis: differs alias of g_DefaultAllocator so the second inline setup recomputes its address like the original
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
extern const char g_000000014167DCF8[];   // 0x000000014167DCF8
struct IUnknownIface;
extern IUnknownIface* g_0000000141E36918;   // 0x0000000141E36918
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void* pCriticalSection);
void sub_00000001409EFE90();   // 0x00000001409EFE90
void sub_00000001409F2570(void (*pfnShutdown)());   // 0x00000001409F2570
struct AllocTag_1409EFEB0 {};
inline void* operator new(unsigned long long nSize, AllocTag_1409EFEB0)
{
    IAllocator* pAllocator = GetAllocator();
    return pAllocator->Allocate((unsigned int)nSize, 0x10);
}
struct HashMap_1409EFEB0
{
    unsigned long long nBucketCount;
    void* pBuckets;
    unsigned long long nSize;
    float fMaxLoadFactor;
};
inline void InitHashMap_1409EFEB0(HashMap_1409EFEB0* pMap)
{
    pMap->nBucketCount = 8;
    pMap->nSize = 0;
    pMap->pBuckets = nullptr;
    pMap->fMaxLoadFactor = 1.0f;
}
struct Object_1409EFEB0
{
    const void* pVtbl;
    HashMap_1409EFEB0 tFirst;
    void* pCriticalSection;
    HashMap_1409EFEB0 tSecond;
    Object_1409EFEB0()
    {
        IAllocator* pAllocator = g_pAllocator;
        pVtbl = g_000000014167DCF8;
        InitHashMap_1409EFEB0(&tFirst);
        if (!pAllocator)
        {
            g_DefaultAllocator2.pVtbl = g_000000014169B820;
            pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator2);
            g_pAllocator = pAllocator;
        }
        pCriticalSection = pAllocator->Allocate(0x28, 0x10);
        InitializeCriticalSection(pCriticalSection);
        InitHashMap_1409EFEB0(&tSecond);
    }
};
// 0x00000001409EFEB0
void sub_00000001409EFEB0()
{
    AllocTag_1409EFEB0 tTag;
    Object_1409EFEB0* pObject = new (tTag) Object_1409EFEB0();
    g_0000000141E36918 = reinterpret_cast<IUnknownIface*>(pObject);
    sub_00000001409F2570(sub_00000001409EFE90);
}
