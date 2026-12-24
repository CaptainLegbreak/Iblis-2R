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
inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }
extern const char g_0000000141645AF8[];   // 0x0000000141645AF8
extern const char g_00000001417120A0[];   // 0x00000001417120A0

struct Object_14137B9C0
{
    const void* pVtbl;                      // 0x00
    void* aFields[10];                      // 0x08

    Object_14137B9C0();   // 0x000000014137B9C0
};

struct Block_141376B10
{
    const void* pVtbl;                      // 0x00
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C
    Object_14137B9C0 tObject;               // 0x10
};

struct Shared_141376B10
{
    Object_14137B9C0* pObject;              // 0x00
    Block_141376B10* pBlock;                // 0x08
};

// Makes a new shared object (zero-initialised, base constructor 0x14137B9C0, then its own vtable) in one block with
// its reference counts.
// 0x0000000141376B10
Shared_141376B10* sub_0000000141376B10(Shared_141376B10* pResult)
{
    Block_141376B10* pBlock = (Block_141376B10*)GetAllocator()->Alloc(sizeof(Block_141376B10), 0x10);
    if (pBlock)
    {
        pBlock->nUses = 1;
        pBlock->nWeaks = 1;
        pBlock->pVtbl = g_0000000141645AF8;
        memset(&pBlock->tObject, 0, sizeof(pBlock->tObject));
        pBlock->tObject.Object_14137B9C0::Object_14137B9C0();
        pBlock->tObject.pVtbl = g_00000001417120A0;
    }
    else
    {
        pBlock = nullptr;
    }
    pResult->pBlock = pBlock;
    pResult->pObject = &pBlock->tObject;
    return pResult;
}
