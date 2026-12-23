typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};

struct DefaultAllocator
{
    const void* pVtbl;
};

extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_0000000141814F80[];   // 0x0000000141814F80

struct Object_14145AFD0;
void sub_000000014147BFC0(Object_14145AFD0* pThis, const void* pA2, const void* pA3);   // 0x000000014147BFC0

struct Object_14145AFD0
{
    char aData[0xB0];

    __forceinline Object_14145AFD0(const void* pA2, const void* pA3) { sub_000000014147BFC0(this, pA2, pA3); }
};

struct RefCount_14145AFD0
{
    const void* pVtbl;      // 0x00
    long nUses;             // 0x08
    long nWeaks;            // 0x0C

    RefCount_14145AFD0()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_0000000141814F80;
    }
};

struct Block_14145AFD0
{
    RefCount_14145AFD0 tCount;   // 0x00
    Object_14145AFD0 tObject;    // 0x10

    __forceinline Block_14145AFD0(const void* pA2, const void* pA3) : tObject(pA2, pA3) {}
};

struct Shared_14145AFD0
{
    Object_14145AFD0* pObject;   // 0x00
    Block_14145AFD0* pRep;       // 0x08
};

// 0x000000014145AFD0
Shared_14145AFD0* sub_000000014145AFD0(Shared_14145AFD0* pResult, const void* pA2, const void* pA3)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Block_14145AFD0), 0x10);
    Block_14145AFD0* pBlock = pMemory ? new (pMemory) Block_14145AFD0(pA2, pA3) : 0;
    pResult->pObject = &pBlock->tObject;
    pResult->pRep = pBlock;
    return pResult;
}
