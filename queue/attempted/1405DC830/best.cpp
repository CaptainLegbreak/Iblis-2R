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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// The same allocator seen through its allocation slot.
struct Allocator_1405DC830
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};

struct RefCount_00000001405DE0C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Object_00000001405DE0C0;
void sub_00000001405DE0C0(Object_00000001405DE0C0* pThis);   // 0x00000001405DE0C0

struct Vector2_1405DC830
{
    float x, y;
    Vector2_1405DC830() : x(0.0f), y(0.0f) {}
};

// The object a handle points at: two locks, a pending shared reference and its settings.
struct Target_1405DC830
{
    _RTL_SRWLOCK tLock0;        // 0x00
    _RTL_SRWLOCK tLock8;        // 0x08
    void* pPending;             // 0x10
    void* pPendingRep;          // 0x18
    int n20;                    // 0x20
    float f24;                  // 0x24
    float f28;                  // 0x28
    float f2C;                  // 0x2C
    Vector2_1405DC830 v30;      // 0x30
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
struct Handle_1405DC830
{
    Target_1405DC830* pObject;          // 0x00
    RefCount_00000001405DE0C0* pRep;    // 0x08
};

// A name with a buffer of its own; the capacity's top bit marks that buffer.
struct Name_1405DC830
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[0xA0];             // 0x18

    Name_1405DC830()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000FULL;
        *pData = 0;
        nCapacity = 0x800000000000009AULL;
    }
    ~Name_1405DC830()
    {
        if ((long long)nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

// A strong reference taken from a handle; empty when the target is gone.
struct Ref_1405DC830
{
    Target_1405DC830* pObject;          // 0x00
    RefCount_00000001405DE0C0* pRep;    // 0x08

    explicit Ref_1405DC830(const Handle_1405DC830& tHandle)
        : pObject(tHandle.pObject), pRep(tHandle.pRep)
    {
        RefCount_00000001405DE0C0* p = pRep;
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
    ~Ref_1405DC830()
    {
        RefCount_00000001405DE0C0* p = pRep;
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
struct Entry_1405DC830
{
    Ref_1405DC830 tRef;                 // 0x00
    Name_1405DC830 tName;               // 0x10
    short wC8;                          // 0xC8
    int nCC;                            // 0xCC

    explicit Entry_1405DC830(const Handle_1405DC830& tHandle) : tRef(tHandle), wC8(0), nCC(0) {}
    bool operator==(const Entry_1405DC830& tOther) const { return tRef.pObject == tOther.tRef.pObject; }
};

struct EntryNode_1405DC830
{
    EntryNode_1405DC830* pPrev;     // 0x00
    EntryNode_1405DC830* pNext;     // 0x08
    Entry_1405DC830 tValue;         // 0x10
};


struct PendingNode_1405DC830
{
    PendingNode_1405DC830* pPrev;   // 0x00
    PendingNode_1405DC830* pNext;   // 0x08
    void* pObject;                  // 0x10
    void* pRep;                     // 0x18
};


extern char g_00000001419973B0[];                          // 0x00000001419973B0  registry list head
extern EntryNode_1405DC830* g_00000001419973B8;            // 0x00000001419973B8  first entry
extern unsigned long long g_00000001419973C0;              // 0x00000001419973C0  entry count
extern PendingNode_1405DC830* g_00000001419973C8;          // 0x00000001419973C8  release queue head (last node)
extern unsigned long long g_00000001419973D8;              // 0x00000001419973D8  release queue count
extern _RTL_SRWLOCK g_0000000141E07438;            // 0x0000000141E07438
extern _RTL_SRWLOCK g_0000000141E07688;            // 0x0000000141E07688


// Removes the target from the registry, queues its pending reference for release and resets its settings.
// 0x00000001405DC830
void sub_00000001405DC830(Handle_1405DC830* pHandle)
{
    Target_1405DC830* pTarget = pHandle->pObject;
    if (!pTarget)
        return;
    AcquireSRWLockExclusive(&g_0000000141E07688);
    AcquireSRWLockExclusive(&pTarget->tLock0);
    AcquireSRWLockExclusive(&pTarget->tLock8);

    EntryNode_1405DC830* pEnd = (EntryNode_1405DC830*)g_00000001419973B0;
    EntryNode_1405DC830* pNode = g_00000001419973B8;
    while (pNode != pEnd && !(pNode->tValue == Entry_1405DC830(*pHandle)))
        pNode = pNode->pNext;
    if (pNode != pEnd)
    {
        pNode->pPrev->pNext = pNode->pNext;
        pNode->pNext->pPrev = pNode->pPrev;
        sub_00000001405DE0C0((Object_00000001405DE0C0*)&pNode->tValue);
        sub_0000000140B3AC60()->Free(pNode);
        --g_00000001419973C0;
    }

    if (pTarget->pPending)
    {
        AcquireSRWLockExclusive(&g_0000000141E07438);
        PendingNode_1405DC830* pNode = (PendingNode_1405DC830*)((Allocator_1405DC830*)sub_0000000140B3AC60())->Allocate(0x20, 0x10);
        pNode->pObject = pTarget->pPending;
        pNode->pRep = pTarget->pPendingRep;
        pTarget->pPending = nullptr;
        pTarget->pPendingRep = nullptr;
        pNode->pPrev = g_00000001419973C8;
        pNode->pNext = (PendingNode_1405DC830*)&g_00000001419973C8;
        g_00000001419973C8 = pNode;
        pNode->pPrev->pNext = pNode;
        ++g_00000001419973D8;
        ReleaseSRWLockExclusive(&g_0000000141E07438);
    }

    pTarget->f28 = 0.5f;
    pTarget->v30 = Vector2_1405DC830();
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
    ReleaseSRWLockExclusive(&g_0000000141E07688);
}
