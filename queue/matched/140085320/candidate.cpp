typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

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

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Control_140B431C0;
void* sub_0000000140B43680(Control_140B431C0* pControl, size_t nAlign, size_t nSize);   // 0x0000000140B43680
extern void* g_0000000141C1BED0;   // 0x0000000141C1BED0
extern _RTL_SRWLOCK g_0000000141C1BED8;   // 0x0000000141C1BED8

struct Owner_140085320;
struct Object_140758200;
Object_140758200* sub_0000000140758200(Object_140758200* pMemory);   // 0x0000000140758200

inline void* PoolAllocate(size_t nSize)
{
    if (!nSize)
        return nullptr;
    AcquireSRWLockExclusive((_RTL_SRWLOCK*)((char*)&g_0000000141C1BED8));
    void* pMemory = sub_0000000140B43680(reinterpret_cast<Control_140B431C0*>(g_0000000141C1BED0), 1, nSize);
    ReleaseSRWLockExclusive((_RTL_SRWLOCK*)((char*)&g_0000000141C1BED8));
    return pMemory;
}

struct Chunk_140085320
{
    size_t nCapacity;                       // 0x00
    size_t nUsed;                           // 0x08
    Chunk_140085320* pNext;                 // 0x10
    char aData[1];                          // 0x18
};

struct Arena_140085320
{
    Chunk_140085320* pHead;                 // 0x00
    size_t nChunkSize;                      // 0x08
    void* p10;                              // 0x10
    Owner_140085320* pOwner;                // 0x18
    Owner_140085320* pOwnerCopy;            // 0x20
};

// Bump allocation from the arena's current chunk (8-byte rounded); starts a new pooled chunk of at least the
// arena's chunk size when the current one is full, creating the owner object on first use.
// 0x0000000140085320
void* sub_0000000140085320(Arena_140085320* pArena, size_t nSize)
{
    if (!nSize)
        return nullptr;
    Chunk_140085320* pChunkLocal = pArena->pHead;
    Chunk_140085320*& pChunk = pChunkLocal;
    size_t nAligned = (nSize + 7) & ~(size_t)7;
    if (!pChunk || pChunk->nUsed + nAligned > pChunk->nCapacity)
    {
        size_t nCapacity = pArena->nChunkSize > nAligned ? pArena->nChunkSize : nAligned;
        if (!pArena->pOwner)
        {
            void* pMemory = GetAllocator()->Allocate(1, 0x10);
            Owner_140085320* pOwner = pMemory ? ((Owner_140085320*)sub_0000000140758200((Object_140758200*)pMemory)) : nullptr;
            pArena->pOwner = pOwner;
            pArena->pOwnerCopy = pOwner;
        }
        pChunk = static_cast<Chunk_140085320*>(PoolAllocate(nCapacity + 0x18));
        if (!pChunk)
            return nullptr;
        pChunk->nCapacity = nCapacity;
        pChunk->nUsed = 0;
        pChunk->pNext = pArena->pHead;
        pArena->pHead = pChunk;
    }
    size_t nUsedLocal = pChunk->nUsed;
    size_t& nUsed = nUsedLocal;
    pChunk->nUsed = nUsed + nAligned;
    return pChunk->aData + nUsed;
}
