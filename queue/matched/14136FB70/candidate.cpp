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

struct Object_14136FB70;
struct Message_13CB7D0;
Message_13CB7D0* sub_000000014133D380(Message_13CB7D0* p);   // 0x000000014133D380

// The object a make_shared block holds; its constructor is 0x14133D380.
struct Object_14136FB70
{
    char aData[0xB8];

    Object_14136FB70() { ((void*)sub_000000014133D380((Message_13CB7D0*)this)); }
};

// The reference counts at the head of the block.
struct RefCount_14136FB70
{
    const void* pVtbl;      // 0x00
    long nUses;             // 0x08
    long nWeaks;            // 0x0C

    RefCount_14136FB70()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_0000000141645AF8;
    }
};

// A make_shared block: the counts, then the object.
struct Block_14136FB70
{
    RefCount_14136FB70 tCount;   // 0x00
    Object_14136FB70 tObject;    // 0x10
};

struct Shared_14136FB70
{
    Object_14136FB70* pObject;   // 0x00
    Block_14136FB70* pRep;       // 0x08
};

// Makes a new shared object in one allocation with its counts.
// 0x000000014136FB70
Shared_14136FB70* sub_000000014136FB70(void* pThis, Shared_14136FB70* pResult)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Block_14136FB70), 0x10);
    Block_14136FB70* pBlock = pMemory ? new (pMemory) Block_14136FB70 : 0;
    pResult->pRep = pBlock;
    pResult->pObject = &pBlock->tObject;
    return pResult;
}
