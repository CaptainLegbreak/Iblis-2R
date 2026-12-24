typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}


extern const char g_0000000141645AF8[];   // 0x0000000141645AF8

struct Object_141369490;
struct Message_141390850
{
    Message_141390850();   // 0x0000000141390850
};

// The object a make_shared block holds; its constructor is 0x141390850.
struct Object_141369490
{
    char aData[0x98];

    Object_141369490() { ((void*)new (this) Message_141390850()); }
};

// The reference counts at the head of the block.
struct RefCount_141369490
{
    const void* pVtbl;      // 0x00
    long nUses;             // 0x08
    long nWeaks;            // 0x0C

    RefCount_141369490()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_0000000141645AF8;
    }
};

// A make_shared block: the counts, then the object.
struct Block_141369490
{
    RefCount_141369490 tCount;   // 0x00
    Object_141369490 tObject;    // 0x10
};

struct Shared_141369490
{
    Object_141369490* pObject;   // 0x00
    Block_141369490* pRep;       // 0x08
};

// Makes a new shared object in one allocation with its counts.
// 0x0000000141369490
Shared_141369490* sub_0000000141369490(void* pThis, Shared_141369490* pResult)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Block_141369490), 0x10);
    Block_141369490* pBlock = pMemory ? new (pMemory) Block_141369490 : 0;
    pResult->pRep = pBlock;
    pResult->pObject = &pBlock->tObject;
    return pResult;
}
