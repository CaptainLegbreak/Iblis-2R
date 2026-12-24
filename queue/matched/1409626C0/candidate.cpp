// The PopcornStencil loader task: copies what it captured, then loads the "PopcornStencil" records with a new list of
// its two owners and the captured options.
#include <initializer_list>
#include <new>

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

struct IMemory_1409386A0;
struct MemoryTable_1409386A0
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_1409386A0* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
struct IMemory_1409386A0
{
    MemoryTable_1409386A0* pTable;
};
IMemory_1409386A0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

void sub_000000014050DC60(void** ppData);   // 0x000000014050DC60

struct Ref_14093FC50 { long nRefs; };

// A counted pointer as the capture keeps it: a copy adds a reference (0x140962420 drops them).
struct Counted_1409626C0
{
    void* p;

    Counted_1409626C0(const Counted_1409626C0& tOther) : p(tOther.p)
    {
        if (p)
            _InterlockedExchangeAdd(&static_cast<Ref_14093FC50*>(p)->nRefs, 1);
    }
};

// A counted handle: a copy adds a reference, the destructor drops it.
struct Handle_1409626C0
{
    void* p;

    Handle_1409626C0(const Counted_1409626C0& tOther) : p(tOther.p)
    {
        if (p)
            _InterlockedExchangeAdd(&static_cast<Ref_14093FC50*>(p)->nRefs, 1);
    }
    Handle_1409626C0(const Handle_1409626C0& tOther) : p(tOther.p)
    {
        if (p)
            _InterlockedExchangeAdd(&static_cast<Ref_14093FC50*>(p)->nRefs, 1);
    }
    ~Handle_1409626C0() { sub_000000014050DC60(&p); }
};

struct Shared_0000000140962420
{
    void* pVtbl;
    long nRefs;   // 0x08
};

// A shared object's pointer: a copy adds a reference.
struct SharedRef_1409626C0
{
    Shared_0000000140962420* p;

    SharedRef_1409626C0(const SharedRef_1409626C0& tOther) : p(tOther.p)
    {
        if (p)
            _InterlockedIncrement(&p->nRefs);
    }
};

inline Handle_1409626C0* Copy_1409626C0(const Handle_1409626C0* pFirst, const Handle_1409626C0* pLast, Handle_1409626C0* pOut)
{
    for (; pFirst != pLast; ++pFirst, ++pOut)
        new (pOut) Handle_1409626C0(*pFirst);
    return pOut;
}

// The owners list the loader takes: owning handles in storage from the allocator.
struct Array_1407D2E40
{
    Handle_1409626C0* pData;                // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Array_1407D2E40(std::initializer_list<Handle_1409626C0> tList)
    {
        IMemory_1409386A0* pMemory = sub_0000000140B3AC60();
        auto pAllocate = pMemory->pTable->pAllocate;
        Handle_1409626C0* pNew = static_cast<Handle_1409626C0*>(pAllocate(pMemory, tList.size() * sizeof(Handle_1409626C0), 16));
        pData = pNew;
        nCapacity = tList.size();
        bNotOwned = 0;
        Copy_1409626C0(tList.begin(), tList.end(), pNew);
        nCount = tList.size();
    }
    ~Array_1407D2E40();   // 0x00000001407D2E40
};

struct Options
{
    const void* pEntries;                   // 0x00
    unsigned long long nEntries;            // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    int nVersion;                           // 0x20
    Options(const Options& tOther);   // 0x0000000140940A40
};

struct Object_14093FC50;
void sub_00000001409386A0(void* pThis_, const char* szName, Object_14093FC50* pOwners, Options* pOptions);   // 0x00000001409386A0

// What the task captured: the loader, its two owners, a shared object and the options.
struct Object_0000000140962420
{
    void* pLoader;                          // 0x00
    Counted_1409626C0 pFirst;               // 0x08
    Counted_1409626C0 pSecond;              // 0x10
    SharedRef_1409626C0 tShared;            // 0x18
    Options tOptions;                       // 0x20

    Object_0000000140962420(const Object_0000000140962420& tOther)
        : pLoader(tOther.pLoader), pFirst(tOther.pFirst), pSecond(tOther.pSecond), tShared(tOther.tShared), tOptions(tOther.tOptions)
    {
    }
};
void sub_0000000140962420(Object_0000000140962420* pThis);   // 0x0000000140962420

struct Capture_1409626C0 : Object_0000000140962420
{
    Capture_1409626C0(const Object_0000000140962420& t) : Object_0000000140962420(t) {}
    ~Capture_1409626C0() { sub_0000000140962420(this); }
};

inline void Load_1409626C0(void* pLoader, const char* szName, Array_1407D2E40&& tOwners, Options* pOptions)
{
    sub_00000001409386A0(pLoader, szName, (Object_14093FC50*)&tOwners, pOptions);
}

inline bool LoadStencil_1409626C0(Capture_1409626C0 t)
{
    Load_1409626C0(t.pLoader, "PopcornStencil", { t.pFirst, t.pSecond }, &t.tOptions);
    return true;
}

struct Task_1409626C0
{
    void* pVtbl;                            // 0x00
    Object_0000000140962420 tCaptured;      // 0x08

    bool sub_00000001409626C0();
};

// 0x00000001409626C0
bool Task_1409626C0::sub_00000001409626C0()
{
    return LoadStencil_1409626C0(tCaptured);
}
