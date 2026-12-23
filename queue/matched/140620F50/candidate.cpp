// EnTT 3.6 (MIT): adds a component with its default values to an entity and tells the listeners.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedExchangeAdd16, _InterlockedCompareExchange)
// The counts of a shared object.
struct RefCount
{
    virtual void Destroy();
    virtual void DeleteThis();
    long nUses;    // 0x08
    long nWeaks;   // 0x0C

    bool IncrefNz()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};
// A shared reference; a copy of one whose object is gone is empty.
struct SharedRef
{
    void* pObject;         // 0x00
    RefCount* pRefCount;   // 0x08

    SharedRef() : pObject(nullptr), pRefCount(nullptr) {}
    SharedRef(const SharedRef& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    SharedRef(SharedRef&& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        t.pObject = nullptr;
        t.pRefCount = nullptr;
    }
};
struct Counted
{
    char _pad00[0xC4];
    long nRefs;    // 0xC4
};
// A counted pointer.
struct CountedRef
{
    Counted* p;

    CountedRef(const CountedRef& t) : p(t.p)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nRefs, 1);
    }
    CountedRef(CountedRef&& t) : p(t.p) { t.p = nullptr; }
    ~CountedRef();
};
struct Shared16
{
    char _pad00[0x28];
    short nRefs;    // 0x28
};
struct SharedRef16
{
    Shared16* p;

    SharedRef16() : p(nullptr) {}
    SharedRef16(const SharedRef16& t) : p(t.p)
    {
        if (p)
            _InterlockedExchangeAdd16(&p->nRefs, 1);
    }
    SharedRef16(SharedRef16&& t) : p(t.p) { t.p = nullptr; }
};
extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd16)
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedDecrement)

struct SharedObject
{
    virtual void Destroy(unsigned int nFlags);
    char pad08[0x20];
    short volatile nRefs;          // +0x28
};

struct PoolAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Pools
{
    char pad000[0x1A8];
    PoolAllocator tAllocator;      // +0x1A8
};

Pools* sub_00000001407C14D0();   // 0x00000001407C14D0

struct RefCount_1405A2720
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;           // +0x08
    long volatile nWeaks;          // +0x0C
};

struct Owner_1405A2720
{
    char pad00[0x28];
    RefCount_1405A2720* pRefCount; // +0x28
    SharedObject* pShared;         // +0x30
};

// 0x00000001405A2720
void sub_00000001405A2720(Owner_1405A2720* pThis)
{
    SharedObject* pShared = pThis->pShared;
    if (pShared)
    {
        if (_InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            sub_00000001407C14D0()->tAllocator.Free(pShared);
        }
    }

    RefCount_1405A2720* pRefCount = pThis->pRefCount;
    if (pRefCount)
    {
        if (_InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            pRefCount->Destroy();
            auto value = _InterlockedExchangeAdd(&pRefCount->nWeaks, -1);
            if (!(value - 1))
                pRefCount->DeleteThis();
        }
    }
}

struct Block
{
    bool b00 = false;       // 0x00
    float f04 = 0.5f;       // 0x04
    float f08 = 50.0f;      // 0x08
    int n0C = 8;            // 0x0C
    int n10 = 3;            // 0x10
};
struct Record_14063C640
{
    Block tBlock;
    void* pValue = nullptr;   // 0x18
    SharedRef tObject;        // 0x20
    SharedRef16 tShared;      // 0x30

    Record_14063C640(const Record_14063C640&) = default;
    Record_14063C640(Record_14063C640&&) = default;
    Record_14063C640& operator=(Record_14063C640&&);
    ~Record_14063C640() { sub_00000001405A2720(reinterpret_cast<Owner_1405A2720*>(this)); }
};

struct Record_14063C640;
Record_14063C640* sub_000000014063C640(void*, Record_14063C640*, Record_14063C640*, Record_14063C640*);   // 0x000000014063C640
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_14063C640>
{
public:
    typedef Record_14063C640 value_type;
    allocator() {}
    Record_14063C640* allocate(size_t n) { return static_cast<Record_14063C640*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Record_14063C640), alignof(Record_14063C640))); }
    void deallocate(Record_14063C640* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Record_14063C640* std::vector<Record_14063C640>::_Umove(Record_14063C640* pFirst, Record_14063C640* pLast, Record_14063C640* pTo) { return (Record_14063C640*)sub_000000014063C640(nullptr, (Record_14063C640*)(pFirst), (Record_14063C640*)(pLast), (Record_14063C640*)(pTo)); }
template<> __forceinline void std::vector<Record_14063C640>::_Umove_if_noexcept(Record_14063C640* pFirst, Record_14063C640* pLast, Record_14063C640* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Record_14063C640>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Record_14063C640>::_Change_array(Record_14063C640* const pNew, const size_t nSize, const size_t nCapacity)
{
    Record_14063C640*& pFirst = _Mypair._Myval2._Myfirst;
    Record_14063C640*& pLast = _Mypair._Myval2._Mylast;
    Record_14063C640*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Record_14063C640>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

template<> template<> __declspec(noalias) Record_14063C640* std::vector<Record_14063C640>::_Emplace_reallocate<Record_14063C640>(Record_14063C640* const pWhere, Record_14063C640&& tValue);   // 0x000000014063BBF0

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0
// iblis: differs EnTT's own name for it

// The component's pool, as EnTT lays it out (sigh_storage_mixin over basic_storage): the sparse set, the components, and who is told
// about new ones.
struct Storage_140620F50 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Record_14063C640> tInstances;   // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    Record_14063C640& Emplace(entt::registry& tRegistry, const entt::entity nEntity);
};

// 0x0000000140620F50
Record_14063C640& Storage_140620F50::Emplace(entt::registry& tRegistry, const entt::entity nEntity)
{
    tInstances.push_back(Record_14063C640{});
    entt::basic_sparse_set<entt::entity>::emplace(nEntity);
    tConstruction.publish(tRegistry, nEntity);
    return tInstances[index(nEntity)];
}
