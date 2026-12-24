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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_0000000141E3F448;   // 0x0000000141E3F448
extern IAllocator* g_0000000141E3F510;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_0000000141E3F510)
    {
        g_0000000141E3F448.pVtbl = g_000000014169B820;
        g_0000000141E3F510 = reinterpret_cast<IAllocator*>(&g_0000000141E3F448);
    }
    return g_0000000141E3F510;
}

struct RefCount_1404D9940
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};
struct SharedPtr_1404D9940
{
    void* pObject;                          // 0x00
    RefCount_1404D9940* pRep;               // 0x08
};

struct Vector_1407DAA40;
void sub_00000001407DAA40(Vector_1407DAA40* pVector, const SharedPtr_1404D9940* pValue);   // 0x00000001407DAA40

struct Resource_1408DD330
{
    char unk0x00[0xC4];
    long volatile nUses;                    // 0xC4
    char unk0xC8[0x18];
    void* pData;                            // 0xE0

    void Release();   // 0x00000001408DD330
};

// The resource handle passed by value: one use, dropped when it goes.
struct ResourceRef_14080AFE0
{
    Resource_1408DD330* p;

    ResourceRef_14080AFE0(const ResourceRef_14080AFE0& t) : p(t.p)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nUses, 1);
    }
    ~ResourceRef_14080AFE0()
    {
        if (p)
            p->Release();
    }
};

void sub_00000001408E2050(void* pObject, ResourceRef_14080AFE0* pResource);   // 0x00000001408E2050

template <class T, unsigned long long N>
struct SmallVector_14080AFE0
{
    T* pData;                               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: the inline storage
    T aInline[N];                           // 0x18

    SmallVector_14080AFE0() : pData(aInline), nSize(0), nCapacity(0x8000000000000000ull | N) {}
};

struct Element72_14080AFE0 { char a[0x48]; };
struct Element16_14080AFE0 { char a[0x10]; };

struct Object_14080AFE0
{
    void* p00 = nullptr;                    // 0x00
    void* a08[5] = {};                      // 0x08
    SmallVector_14080AFE0<Element72_14080AFE0, 4> tFirst;     // 0x30
    SmallVector_14080AFE0<Element16_14080AFE0, 1> tSecond;    // 0x168
    int n190 = 0;                           // 0x190
};

extern void* g_000000014166C810[];   // 0x000000014166C810

struct alignas(16) Block_14080AFE0
{
    void** pVtbl;                           // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
    Object_14080AFE0 tObject;               // 0x10

    Block_14080AFE0() : nUses(1), nWeaks(1)
    {
        pVtbl = g_000000014166C810;
    }
};

struct Result_14080AFE0 : SharedPtr_1404D9940
{
    Result_14080AFE0() { pObject = nullptr; pRep = nullptr; }
    void Reset(void* pNewObject, RefCount_1404D9940* pNewRep)
    {
        pObject = pNewObject;
        RefCount_1404D9940* pOld = pRep;
        pRep = pNewRep;
        if (pOld && _InterlockedExchangeAdd(&pOld->nUses, -1) == 1)
        {
            pOld->Destroy();
            if (_InterlockedExchangeAdd(&pOld->nWeaks, -1) - 1 == 0)
                pOld->DeleteThis();
        }
    }
};

struct Manager_14080AFE0
{
    char unk0x00[0x24F58];
    _RTL_SRWLOCK tLock;                     // 0x24F58
    char tList[0x18];                       // 0x24F60

    Result_14080AFE0 sub_000000014080AFE0(ResourceRef_14080AFE0 tResource);
};

// 0x000000014080AFE0
Result_14080AFE0 Manager_14080AFE0::sub_000000014080AFE0(ResourceRef_14080AFE0 tResource)
{
    Result_14080AFE0 tResult;
    if (tResource.p->pData)
    {
        Block_14080AFE0* pBlock = new (GetAllocator()->Allocate(sizeof(Block_14080AFE0), alignof(Block_14080AFE0))) Block_14080AFE0();
        tResult.Reset(&pBlock->tObject, (RefCount_1404D9940*)pBlock);
        AcquireSRWLockExclusive(&tLock);
        sub_00000001407DAA40((Vector_1407DAA40*)tList, &tResult);
        ReleaseSRWLockExclusive(&tLock);
        sub_00000001408E2050(tResult.pObject, &ResourceRef_14080AFE0(tResource));
    }
    return tResult;
}
