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

struct Control_140BBD210;
void* sub_0000000140BBD990(Control_140BBD210* pControl, size_t nAlign, size_t nSize);   // 0x0000000140BBD990
extern void* g_0000000141D0B0F0;   // 0x0000000141D0B0F0
extern _RTL_SRWLOCK g_0000000141D0B0F8;   // 0x0000000141D0B0F8

struct Owner_14006B3A0;
struct Object_1407C8F40;
Object_1407C8F40* sub_00000001407C8F40(Object_1407C8F40* pMemory);   // 0x00000001407C8F40

inline void* PoolAllocate(size_t nSize)
{
    if (!nSize)
        return nullptr;
    AcquireSRWLockExclusive((_RTL_SRWLOCK*)((char*)&g_0000000141D0B0F8));
    void* pMemory = sub_0000000140BBD990(reinterpret_cast<Control_140BBD210*>(g_0000000141D0B0F0), 1, nSize);
    ReleaseSRWLockExclusive((_RTL_SRWLOCK*)((char*)&g_0000000141D0B0F8));
    return pMemory;
}

struct Chunk_14006B3A0
{
    size_t nCapacity;                       // 0x00
    size_t nUsed;                           // 0x08
    Chunk_14006B3A0* pNext;                 // 0x10
    char aData[1];                          // 0x18
};

struct Arena_14006B3A0
{
    Chunk_14006B3A0* pHead;                 // 0x00
    size_t nChunkSize;                      // 0x08
    void* p10;                              // 0x10
    Owner_14006B3A0* pOwner;                // 0x18
    Owner_14006B3A0* pOwnerCopy;            // 0x20
};

// Bump allocation from the arena's current chunk (8-byte rounded); starts a new pooled chunk of at least the
// arena's chunk size when the current one is full, creating the owner object on first use.
// 0x000000014006B3A0
void* sub_000000014006B3A0(Arena_14006B3A0* pArena, size_t nSize)
{
    if (!nSize)
        return nullptr;
    Chunk_14006B3A0* pChunkLocal = pArena->pHead;
    Chunk_14006B3A0*& pChunk = pChunkLocal;
    size_t nAligned = (nSize + 7) & ~(size_t)7;
    if (!pChunk || pChunk->nUsed + nAligned > pChunk->nCapacity)
    {
        size_t nCapacity = pArena->nChunkSize > nAligned ? pArena->nChunkSize : nAligned;
        if (!pArena->pOwner)
        {
            void* pMemory = GetAllocator()->Allocate(1, 0x10);
            Owner_14006B3A0* pOwner = pMemory ? ((Owner_14006B3A0*)sub_00000001407C8F40((Object_1407C8F40*)pMemory)) : nullptr;
            pArena->pOwner = pOwner;
            pArena->pOwnerCopy = pOwner;
        }
        pChunk = static_cast<Chunk_14006B3A0*>(PoolAllocate(nCapacity + 0x18));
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
