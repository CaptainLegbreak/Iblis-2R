struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Link_140B5FD80
{
    Link_140B5FD80* pNext;
    Link_140B5FD80* pPrev;
    void Reset()
    {
        pNext = this;
        pPrev = this;
    }
};

// An intrusive list: clearing it unlinks every node.
struct List_140B5FD80
{
    Link_140B5FD80 tHead;
    void Clear()
    {
        Link_140B5FD80* pNode = tHead.pNext;
        while (pNode != &tHead)
        {
            Link_140B5FD80* pNext = pNode->pNext;
            pNode->Reset();
            pNode = pNext;
        }
        tHead.Reset();
    }
};

struct FreeList_140B5FD80
{
    Link_140B5FD80 tHead;
    void Clear()
    {
        Link_140B5FD80* pNode = tHead.pNext;
        while (pNode != &tHead)
        {
            Link_140B5FD80* pNext = pNode->pNext;
            pNode->Reset();
            pNode = pNext;
        }
        tHead.pPrev = &tHead;
        tHead.pNext = &tHead;
    }
};

struct Allocator_140B5FD80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);       // 0x20
};

struct Table_140B33880;
void sub_0000000140B33880(Table_140B33880* pTable);   // 0x0000000140B33880
struct Object_140B60170;
void sub_0000000140B60170(Object_140B60170* pObject);   // 0x0000000140B60170
void sub_0000000140B60B70(void* pObject);   // 0x0000000140B60B70
extern void* g_000000014177E6B8[];   // 0x000000014177E6B8

struct Pool_140B5FD80
{
    void** pVtbl;                           // 0x00
};

struct Heap_140B5FD80
{
    Allocator_140B5FD80* pAllocator;        // 0x000
    char t008[0x290 - 0x08];                // 0x008
    void* pMemory;                          // 0x290
    char unk298[0x2B0 - 0x298];
    Pool_140B5FD80 tPool;                   // 0x2B0
    char unk2B8[0x2C0 - 0x2B8];
    List_140B5FD80 tPending;                // 0x2C0
    char tTable[0x300 - 0x2D0];             // 0x2D0
    char tLock[0x318 - 0x300];              // 0x300
    FreeList_140B5FD80 tFree;                   // 0x318

    ~Heap_140B5FD80()
    {
        _RTL_SRWLOCK* pLock = reinterpret_cast<_RTL_SRWLOCK*>(tLock);
        AcquireSRWLockExclusive(pLock);
        tPending.Clear();
        sub_0000000140B33880(reinterpret_cast<Table_140B33880*>(tTable));
        ReleaseSRWLockExclusive(pLock);
        pAllocator->Free(pMemory);
        tFree.Clear();
        tPool.pVtbl = g_000000014177E6B8;
        sub_0000000140B60170(reinterpret_cast<Object_140B60170*>(&tPool));
        sub_0000000140B60B70(t008);
    }
};

// Destroys the heap and gives its memory back.
// 0x0000000140B5FD80
void sub_0000000140B5FD80(Allocator_140B5FD80* pThis, Heap_140B5FD80* pHeap)
{
    if (pHeap)
    {
        pHeap->~Heap_140B5FD80();
        pThis->Free(pHeap);
    }
}
