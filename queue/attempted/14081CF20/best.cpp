// Builds three "Small Node Pool" allocators (128K, 256K and 512K of 8-byte-aligned nodes), each with its lock and
// a block list sized for 0x200, 0x800 and 0x2000 nodes.
#include "D2R/Allocator.h"
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct _RTL_CRITICAL_SECTION_14081CF20
{
    void* aData[5];
};
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(_RTL_CRITICAL_SECTION_14081CF20* pSection);

struct NodePool_14081CF20;

// The pool's block list: an intrusive ring whose head points at itself when empty.
struct BlockList_14081CF20
{
    void* pFirst;   // 0x00
    BlockList_14081CF20* pNext;   // 0x08
    BlockList_14081CF20* pPrev;   // 0x10
    bool bLocked;   // 0x18

    BlockList_14081CF20() : pFirst(0), pNext(this), pPrev(this), bLocked(false) {}
};

struct PoolImpl_14081CF20
{
    NodePool_14081CF20* pOwner;   // 0x00
    int nNodesPerBlock;   // 0x08
    bool bGrow;   // 0x0C
    BlockList_14081CF20 tBlocks;   // 0x10
    void* p30;   // 0x30

    PoolImpl_14081CF20(NodePool_14081CF20* pOwnerIn, int nNodes) : pOwner(pOwnerIn), nNodesPerBlock(nNodes), bGrow(true), p30(0) {}

    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct NodePool_14081CF20
{
    void* p00;   // 0x00
    const char* szName;   // 0x08
    void* p10;   // 0x10
    unsigned long long nSize;   // 0x18
    void* p20;   // 0x20
    unsigned short nAlignment;   // 0x28
    bool bFlag;   // 0x2A
    _RTL_CRITICAL_SECTION_14081CF20 tLock;   // 0x30
    PoolImpl_14081CF20* pImpl;   // 0x58

    NodePool_14081CF20() : p00(0), p10(0), nSize(0), p20(0), nAlignment(0), bFlag(false)
    {
        szName = 0;
        InitializeCriticalSection(&tLock);
        memset(&pImpl, 0, sizeof(pImpl));
    }

    __forceinline void Init(const char* szNameIn, unsigned int nSizeIn, int nNodes)
    {
        IAllocator* pAllocator = GetAllocator();
        szName = szNameIn;
        *(unsigned int*)&nSize = nSizeIn;
        nAlignment = 8;
        bFlag = false;
        void* pMemory = pAllocator->Allocate(sizeof(PoolImpl_14081CF20), 0x10);
        pImpl = pMemory ? ::new (pMemory) PoolImpl_14081CF20(this, nNodes) : 0;
    }
};

struct NodePools_14081CF20
{
    NodePool_14081CF20 tSmall;   // 0x00
    NodePool_14081CF20 tMedium;   // 0x60
    NodePool_14081CF20 tLarge;   // 0xC0

    NodePools_14081CF20* sub_000000014081CF20();
};

// 0x000000014081CF20
NodePools_14081CF20* NodePools_14081CF20::sub_000000014081CF20()
{
    NodePool_14081CF20* pSmall = new (&tSmall) NodePool_14081CF20();
    NodePool_14081CF20* pMedium = new (&tMedium) NodePool_14081CF20();
    NodePool_14081CF20* pLarge = new (&tLarge) NodePool_14081CF20();
    pSmall->Init("Small Node Pool", 0x20000, 0x200);
    pMedium->Init("Small Node Pool", 0x40000, 0x800);
    pLarge->Init("Small Node Pool", 0x80000, 0x2000);
    return this;
}
