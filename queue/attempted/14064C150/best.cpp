extern "C" long _InterlockedExchangeAdd(volatile long* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(volatile long* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// The same allocator seen through its allocation slot.
struct Allocator_14064C150
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};

struct RefCount_000000014064D9E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Object_000000014064D9E0;
void sub_000000014064D9E0(Object_000000014064D9E0* pThis);   // 0x000000014064D9E0

struct Vector2_14064C150
{
    float x, y;
    Vector2_14064C150() : x(0.0f), y(0.0f) {}
};

// The object a handle points at: two locks, a pending shared reference and its settings.
struct Target_14064C150
{
    _RTL_SRWLOCK tLock0;        // 0x00
    _RTL_SRWLOCK tLock8;        // 0x08
    void* pPending;             // 0x10
    void* pPendingRep;          // 0x18
    int n20;                    // 0x20
    float f24;                  // 0x24
    float f28;                  // 0x28
    float f2C;                  // 0x2C
    Vector2_14064C150 v30;      // 0x30
    int n38;                    // 0x38
    bool b3C;                   // 0x3C
    int n40;                    // 0x40
    int n44;                    // 0x44
    int n48;                    // 0x48
    int n4C;                    // 0x4C
    float f50;                  // 0x50
    int n54;                    // 0x54
    int n58;                    // 0x58
    bool b5C;                   // 0x5C
    int n60;                    // 0x60
    short w64;                  // 0x64
    int n68;                    // 0x68
};

// A weak reference to a target.
struct Handle_14064C150
{
    Target_14064C150* pObject;          // 0x00
    RefCount_000000014064D9E0* pRep;    // 0x08
};

// A name with a buffer of its own; the capacity's top bit marks that buffer.
struct Name_14064C150
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[0xA0];             // 0x18

    Name_14064C150()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000FULL;
        *pData = 0;
        nCapacity = 0x800000000000009AULL;
    }
    ~Name_14064C150()
    {
        if ((long long)nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

// A strong reference taken from a handle; empty when the target is gone.
struct Ref_14064C150
{
    Target_14064C150* pObject;          // 0x00
    RefCount_000000014064D9E0* pRep;    // 0x08

    explicit Ref_14064C150(const Handle_14064C150& tHandle)
        : pObject(tHandle.pObject), pRep(tHandle.pRep)
    {
        RefCount_000000014064D9E0* p = pRep;
        if (p)
        {
            long nUses = p->nUses;
            for (;;)
            {
                if (nUses == 0)
                {
                    pObject = nullptr;
                    break;
                }
                long nSeen = _InterlockedCompareExchange(&p->nUses, nUses + 1, nUses);
                if (nSeen == nUses)
                    break;
                nUses = nSeen;
            }
        }
    }
    ~Ref_14064C150()
    {
        RefCount_000000014064D9E0* p = pRep;
        if (p)
        {
            if (_InterlockedExchangeAdd(&p->nUses, -1) == 1)
            {
                p->Destroy();
                if (_InterlockedExchangeAdd(&p->nWeaks, -1) == 1)
                    p->DeleteThis();
            }
        }
    }
};

// A registered target: a strong reference and a name.
struct Entry_14064C150
{
    Ref_14064C150 tRef;                 // 0x00
    Name_14064C150 tName;               // 0x10
    short wC8;                          // 0xC8
    int nCC;                            // 0xCC

    explicit Entry_14064C150(const Handle_14064C150& tHandle) : tRef(tHandle), wC8(0), nCC(0) {}
    bool operator==(const Entry_14064C150& tOther) const { return tRef.pObject == tOther.tRef.pObject; }
};

struct EntryNode_14064C150
{
    EntryNode_14064C150* pPrev;     // 0x00
    EntryNode_14064C150* pNext;     // 0x08
    Entry_14064C150 tValue;         // 0x10
};


struct PendingNode_14064C150
{
    PendingNode_14064C150* pPrev;   // 0x00
    PendingNode_14064C150* pNext;   // 0x08
    void* pObject;                  // 0x10
    void* pRep;                     // 0x18
};


extern char g_0000000141A86588[];                          // 0x0000000141A86588  registry list head
extern EntryNode_14064C150* g_0000000141A86590;            // 0x0000000141A86590  first entry
extern unsigned long long g_0000000141A86598;              // 0x0000000141A86598  entry count
extern PendingNode_14064C150* g_0000000141A865A0;          // 0x0000000141A865A0  release queue head (last node)
extern unsigned long long g_0000000141A865B0;              // 0x0000000141A865B0  release queue count
extern _RTL_SRWLOCK g_0000000141EF68E0;            // 0x0000000141EF68E0
extern _RTL_SRWLOCK g_0000000141EF68F0;            // 0x0000000141EF68F0


// Removes the target from the registry, queues its pending reference for release and resets its settings.
// 0x000000014064C150
void sub_000000014064C150(Handle_14064C150* pHandle)
{
    Target_14064C150* pTarget = pHandle->pObject;
    if (!pTarget)
        return;
    AcquireSRWLockExclusive(&g_0000000141EF68F0);
    AcquireSRWLockExclusive(&pTarget->tLock0);
    AcquireSRWLockExclusive(&pTarget->tLock8);

    EntryNode_14064C150* pEnd = (EntryNode_14064C150*)g_0000000141A86588;
    EntryNode_14064C150* pNode = g_0000000141A86590;
    while (pNode != pEnd && !(pNode->tValue == Entry_14064C150(*pHandle)))
        pNode = pNode->pNext;
    if (pNode != pEnd)
    {
        pNode->pPrev->pNext = pNode->pNext;
        pNode->pNext->pPrev = pNode->pPrev;
        sub_000000014064D9E0((Object_000000014064D9E0*)&pNode->tValue);
        sub_0000000140BB4BD0()->Free(pNode);
        --g_0000000141A86598;
    }

    if (pTarget->pPending)
    {
        AcquireSRWLockExclusive(&g_0000000141EF68E0);
        PendingNode_14064C150* pNode = (PendingNode_14064C150*)((Allocator_14064C150*)sub_0000000140BB4BD0())->Allocate(0x20, 0x10);
        pNode->pObject = pTarget->pPending;
        pNode->pRep = pTarget->pPendingRep;
        pTarget->pPending = nullptr;
        pTarget->pPendingRep = nullptr;
        pNode->pPrev = g_0000000141A865A0;
        pNode->pNext = (PendingNode_14064C150*)&g_0000000141A865A0;
        g_0000000141A865A0 = pNode;
        pNode->pPrev->pNext = pNode;
        ++g_0000000141A865B0;
        ReleaseSRWLockExclusive(&g_0000000141EF68E0);
    }

    pTarget->f28 = 0.5f;
    pTarget->v30 = Vector2_14064C150();
    pTarget->n38 = 0;
    pTarget->f24 = 1.0f;
    pTarget->f2C = 1.0f;
    pTarget->n20 = 0;
    pTarget->b3C = false;
    pTarget->n40 = 0;
    pTarget->n44 = 1;
    pTarget->n48 = 0;
    pTarget->n4C = 0;
    pTarget->f50 = 1.0f;
    pTarget->n54 = 0;
    if (pTarget->b5C)
        pTarget->b5C = false;
    pTarget->n60 = 0;
    pTarget->w64 = 0;
    pTarget->n68 = 0;

    ReleaseSRWLockExclusive(&pTarget->tLock8);
    ReleaseSRWLockExclusive(&pTarget->tLock0);
    ReleaseSRWLockExclusive(&g_0000000141EF68F0);
}
