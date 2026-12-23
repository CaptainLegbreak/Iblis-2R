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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}


extern const char g_00000001417320F0[];   // 0x00000001417320F0

struct Object_1413F8280;
struct Message_14141F670
{
    Message_14141F670();   // 0x000000014141F670
};

// The object a make_shared block holds; its constructor is 0x14141F670.
struct Object_1413F8280
{
    char aData[0x98];

    Object_1413F8280() { ((void*)new (this) Message_14141F670()); }
};

// The reference counts at the head of the block.
struct RefCount_1413F8280
{
    const void* pVtbl;      // 0x00
    long nUses;             // 0x08
    long nWeaks;            // 0x0C

    RefCount_1413F8280()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_00000001417320F0;
    }
};

// A make_shared block: the counts, then the object.
struct Block_1413F8280
{
    RefCount_1413F8280 tCount;   // 0x00
    Object_1413F8280 tObject;    // 0x10
};

struct Shared_1413F8280
{
    Object_1413F8280* pObject;   // 0x00
    Block_1413F8280* pRep;       // 0x08
};

// Makes a new shared object in one allocation with its counts.
// 0x00000001413F8280
Shared_1413F8280* sub_00000001413F8280(void* pThis, Shared_1413F8280* pResult)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Block_1413F8280), 0x10);
    Block_1413F8280* pBlock = pMemory ? new (pMemory) Block_1413F8280 : 0;
    pResult->pRep = pBlock;
    pResult->pObject = &pBlock->tObject;
    return pResult;
}
