struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Link_140AE5E20
{
    Link_140AE5E20* pNext;
    Link_140AE5E20* pPrev;
    void Reset()
    {
        pNext = this;
        pPrev = this;
    }
};

// An intrusive list: clearing it unlinks every node.
struct List_140AE5E20
{
    Link_140AE5E20 tHead;
    void Clear()
    {
        Link_140AE5E20* pNode = tHead.pNext;
        while (pNode != &tHead)
        {
            Link_140AE5E20* pNext = pNode->pNext;
            pNode->Reset();
            pNode = pNext;
        }
        tHead.Reset();
    }
};

struct FreeList_140AE5E20
{
    Link_140AE5E20 tHead;
    void Clear()
    {
        Link_140AE5E20* pNode = tHead.pNext;
        while (pNode != &tHead)
        {
            Link_140AE5E20* pNext = pNode->pNext;
            pNode->Reset();
            pNode = pNext;
        }
        tHead.pPrev = &tHead;
        tHead.pNext = &tHead;
    }
};

struct Allocator_140AE5E20
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);       // 0x20
};

struct Table_140AB98C0;
void sub_0000000140AB98C0(Table_140AB98C0* pTable);   // 0x0000000140AB98C0
struct Object_140AE6210;
void sub_0000000140AE6210(Object_140AE6210* pObject);   // 0x0000000140AE6210
void sub_0000000140AE6C10(void* pObject);   // 0x0000000140AE6C10
extern void* g_00000001416913D8[];   // 0x00000001416913D8

struct Pool_140AE5E20
{
    void** pVtbl;                           // 0x00
};

struct Heap_140AE5E20
{
    Allocator_140AE5E20* pAllocator;        // 0x000
    char t008[0x290 - 0x08];                // 0x008
    void* pMemory;                          // 0x290
    char unk298[0x2B0 - 0x298];
    Pool_140AE5E20 tPool;                   // 0x2B0
    char unk2B8[0x2C0 - 0x2B8];
    List_140AE5E20 tPending;                // 0x2C0
    char tTable[0x300 - 0x2D0];             // 0x2D0
    char tLock[0x318 - 0x300];              // 0x300
    FreeList_140AE5E20 tFree;                   // 0x318

    ~Heap_140AE5E20()
    {
        _RTL_SRWLOCK* pLock = reinterpret_cast<_RTL_SRWLOCK*>(tLock);
        AcquireSRWLockExclusive(pLock);
        tPending.Clear();
        sub_0000000140AB98C0(reinterpret_cast<Table_140AB98C0*>(tTable));
        ReleaseSRWLockExclusive(pLock);
        pAllocator->Free(pMemory);
        tFree.Clear();
        tPool.pVtbl = g_00000001416913D8;
        sub_0000000140AE6210(reinterpret_cast<Object_140AE6210*>(&tPool));
        sub_0000000140AE6C10(t008);
    }
};

// Destroys the heap and gives its memory back.
// 0x0000000140AE5E20
void sub_0000000140AE5E20(Allocator_140AE5E20* pThis, Heap_140AE5E20* pHeap)
{
    if (pHeap)
    {
        pHeap->~Heap_140AE5E20();
        pThis->Free(pHeap);
    }
}
