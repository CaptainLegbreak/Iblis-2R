// iblis: std:c++17
// Makes a new shared object for a resource that has data, registers it in the manager's list under its lock and
// hands it the resource; returns it (empty when the resource has no data).
#include <new>

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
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

struct RefCount_140548190
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};
struct SharedPtr_140548190
{
    void* pObject;                          // 0x00
    RefCount_140548190* pRep;               // 0x08
};

struct Vector_14084BB80;
void sub_000000014084BB80(Vector_14084BB80* pVector, const SharedPtr_140548190* pValue);   // 0x000000014084BB80

struct Resource_14094EC60
{
    char unk0x00[0xC4];
    long volatile nUses;                    // 0xC4
    char unk0xC8[0x18];
    void* pData;                            // 0xE0

    void Release();   // 0x000000014094EC60
};

// The resource handle passed by value: one use, dropped when it goes.
struct ResourceRef_14087C1F0
{
    Resource_14094EC60* p;

    ResourceRef_14087C1F0(const ResourceRef_14087C1F0& t) : p(t.p)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nUses, 1);
    }
    ~ResourceRef_14087C1F0()
    {
        if (p)
            p->Release();
    }
};

void sub_0000000140954D60(void* pObject, ResourceRef_14087C1F0* pResource);   // 0x0000000140954D60

template <class T, unsigned long long N>
struct SmallVector_14087C1F0
{
    T* pData;                               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: the inline storage
    T aInline[N];                           // 0x18

    SmallVector_14087C1F0() : pData(aInline), nSize(0), nCapacity(0x8000000000000000ull | N) {}
};

struct Element72_14087C1F0 { char a[0x48]; };
struct Element16_14087C1F0 { char a[0x10]; };

struct Object_14087C1F0
{
    void* p00 = nullptr;                    // 0x00
    void* a08[5] = {};                      // 0x08
    SmallVector_14087C1F0<Element72_14087C1F0, 4> tFirst;     // 0x30
    SmallVector_14087C1F0<Element16_14087C1F0, 1> tSecond;    // 0x168
    int n190 = 0;                           // 0x190
};

extern void* g_0000000141759948[];   // 0x0000000141759948

struct alignas(16) Block_14087C1F0
{
    void** pVtbl;                           // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
    Object_14087C1F0 tObject;               // 0x10

    Block_14087C1F0() : nUses(1), nWeaks(1)
    {
        pVtbl = g_0000000141759948;
    }
};

struct Result_14087C1F0 : SharedPtr_140548190
{
    Result_14087C1F0() { pObject = nullptr; pRep = nullptr; }
    void Reset(void* pNewObject, RefCount_140548190* pNewRep)
    {
        pObject = pNewObject;
        RefCount_140548190* pOld = pRep;
        pRep = pNewRep;
        if (pOld && _InterlockedExchangeAdd(&pOld->nUses, -1) == 1)
        {
            pOld->Destroy();
            if (_InterlockedExchangeAdd(&pOld->nWeaks, -1) - 1 == 0)
                pOld->DeleteThis();
        }
    }
};

struct Manager_14087C1F0
{
    char unk0x00[0x24F58];
    _RTL_SRWLOCK tLock;                     // 0x24F58
    char tList[0x18];                       // 0x24F60

    Result_14087C1F0 sub_000000014087C1F0(ResourceRef_14087C1F0 tResource);
};

// 0x000000014087C1F0
Result_14087C1F0 Manager_14087C1F0::sub_000000014087C1F0(ResourceRef_14087C1F0 tResource)
{
    Result_14087C1F0 tResult;
    if (tResource.p->pData)
    {
        Block_14087C1F0* pBlock = new (GetAllocator()->Allocate(sizeof(Block_14087C1F0), alignof(Block_14087C1F0))) Block_14087C1F0();
        tResult.Reset(&pBlock->tObject, (RefCount_140548190*)pBlock);
        AcquireSRWLockExclusive(&tLock);
        sub_000000014084BB80((Vector_14084BB80*)tList, &tResult);
        ReleaseSRWLockExclusive(&tLock);
        sub_0000000140954D60(tResult.pObject, &ResourceRef_14087C1F0(tResource));
    }
    return tResult;
}
