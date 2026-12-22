extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }
struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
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

struct Block_140069180
{
    void* pNext;                                // 0x00
    unsigned long long nSize;                   // 0x08
    void* pFirst;                               // 0x10
    void* pLast;                                // 0x18
    void* pFree;                                // 0x20
};

struct BlockList_140069180
{
    Block_140069180* pHead;            // 0x00
    Block_140069180* pCurrent;                  // 0x08

    BlockList_140069180() : pHead(nullptr), pCurrent(nullptr) {}

    void Reserve()
    {
    if (!pHead)
    {
        Block_140069180* pBlock = (Block_140069180*)GetAllocator()->Alloc(sizeof(Block_140069180), 0x10);
        if (pBlock)
        {
            pBlock->pNext = nullptr;
            pBlock->nSize = 0x10000;
            pBlock->pFirst = nullptr;
            pBlock->pLast = nullptr;
            pBlock->pFree = nullptr;
        }
        else
        {
            pBlock = nullptr;
        }
        pHead = pBlock;
        pCurrent = pBlock;
    }
    }
};

struct Pair_140069180
{
    void* pFirst;                               // 0x00
    void* pSecond;                              // 0x08
};

struct Pool_140069180
{
    Pair_140069180 range;                       // 0x00
    BlockList_140069180 blocks;                 // 0x10
    void* pUnknown20;                           // 0x20
    void* pUnknown28;                           // 0x28
    void* pUnknown30;                           // 0x30
    void* pUnknown38;                           // 0x38
    void* pUnknown40;                           // 0x40
    unsigned long long nGranularity;            // 0x48
    int nCount;                                 // 0x50
    void* pUnknown58;                           // 0x58

    Pool_140069180()
        : range(), blocks(), pUnknown20(nullptr), pUnknown28(nullptr), pUnknown30(nullptr),
          pUnknown38(nullptr), pUnknown40(nullptr), nGranularity(0x400), nCount(0), pUnknown58(nullptr)
    {
        _ReadWriteBarrier();
        blocks.Reserve();
    }
};

// Clears the pool and gives it a first 64 KB block.
// 0x0000000140069180
Pool_140069180* sub_0000000140069180(Pool_140069180* pPool)
{
    __assume(pPool != 0);
    return new (pPool) Pool_140069180();
}
