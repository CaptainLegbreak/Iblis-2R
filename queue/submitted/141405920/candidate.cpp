extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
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
inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }
extern const char g_00000001417320F0[];   // 0x00000001417320F0
extern const char g_00000001417FF3B0[];   // 0x00000001417FF3B0

struct Object_14140A7E0
{
    const void* pVtbl;                      // 0x00
    void* aFields[10];                      // 0x08

    Object_14140A7E0();   // 0x000000014140A7E0
};

struct Block_141405920
{
    const void* pVtbl;                      // 0x00
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C
    Object_14140A7E0 tObject;               // 0x10
};

struct Shared_141405920
{
    Object_14140A7E0* pObject;              // 0x00
    Block_141405920* pBlock;                // 0x08
};

// Makes a new shared object (zero-initialised, base constructor 0x14140A7E0, then its own vtable) in one block with
// its reference counts.
// 0x0000000141405920
Shared_141405920* sub_0000000141405920(Shared_141405920* pResult)
{
    Block_141405920* pBlock = (Block_141405920*)GetAllocator()->Alloc(sizeof(Block_141405920), 0x10);
    if (pBlock)
    {
        pBlock->nUses = 1;
        pBlock->nWeaks = 1;
        pBlock->pVtbl = g_00000001417320F0;
        memset(&pBlock->tObject, 0, sizeof(pBlock->tObject));
        pBlock->tObject.Object_14140A7E0::Object_14140A7E0();
        pBlock->tObject.pVtbl = g_00000001417FF3B0;
    }
    else
    {
        pBlock = nullptr;
    }
    pResult->pBlock = pBlock;
    pResult->pObject = &pBlock->tObject;
    return pResult;
}
