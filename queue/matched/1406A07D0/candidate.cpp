// Microsoft's std::vector<T>::_Emplace_reallocate, with the game's allocator: grows the vector and puts the new element in place.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>

// The game's allocator object: Allocate is its second function, Free its fifth.
struct IAllocator_1404CEF10
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_1404CEF10* sub_000000014066C7B0();   // 0x000000014066C7B0

#include <intrin.h>
#include <memory>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct RefCount_1404D9940
{
    void* pVtbl;                            // 0x00
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    // Takes a use only while the count is non-zero (std::_Ref_count_base::_Incref_nz).
    bool IncrefNz()
    {
        long nCount = __iso_volatile_load32(reinterpret_cast<volatile int*>(&nUses));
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
// A shared reference; a copy is taken only while the object is still alive.
struct SharedPtr_1404D9940
{
    void* pObject;                          // 0x00
    RefCount_1404D9940* pRefCount;          // 0x08

    SharedPtr_1404D9940(const SharedPtr_1404D9940& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
};
typedef const SharedPtr_1404D9940* From_1406A07D0;
typedef SharedPtr_1404D9940* To_1406A07D0;
static __forceinline void Copy1(From_1406A07D0 pFirst, From_1406A07D0 pLast, To_1406A07D0 pTo) { for (; pFirst != pLast; ++pFirst, ++pTo) new (static_cast<void*>(pTo)) SharedPtr_1404D9940(*pFirst); }
static __forceinline To_1406A07D0 Copy2(From_1406A07D0 pFirst, From_1406A07D0 pLast, To_1406A07D0 pTo) { while (pFirst != pLast) { new (static_cast<void*>(pTo)) SharedPtr_1404D9940(*pFirst); ++pTo; ++pFirst; } return pTo; }
static __forceinline To_1406A07D0 Copy3(From_1406A07D0 pFirst, From_1406A07D0 pLast, To_1406A07D0 pTo) { const To_1406A07D0 pStart = pTo; for (From_1406A07D0 p = pFirst; p != pLast; ++p) new (static_cast<void*>(pStart + (p - pFirst))) SharedPtr_1404D9940(*p); return pTo; }
static __forceinline void Copy4(From_1406A07D0 pFirst, From_1406A07D0 pLast, To_1406A07D0 pTo) { const long long nOffset = (char*)pTo - (const char*)pFirst; for (; pFirst != pLast; ++pFirst) new ((char*)pFirst + nOffset) SharedPtr_1404D9940(*pFirst); }
static __forceinline void Copy7(From_1406A07D0 pFirst, unsigned long long n, To_1406A07D0 pTo) { for (unsigned long long i = 0; i < n; ++i) new (static_cast<void*>(pTo + i)) SharedPtr_1404D9940(pFirst[i]); }
struct Member38_14050F630;
void sub_0000000140510310(Member38_14050F630* pThis, Member38_14050F630* pRight);   // 0x0000000140510310
// A vector with room for sixteen references of its own; the top bit of the capacity word says that it uses that room.
struct References_1406A07D0
{
    SharedPtr_1404D9940* pData;             // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    unsigned long long aRoom[32];           // 0x18

    __forceinline References_1406A07D0()
    {
        nSize = 0;
        pData = reinterpret_cast<SharedPtr_1404D9940*>(aRoom);
        nCapacity = 16;
        bNotOwned = 1;
    }
    __forceinline References_1406A07D0(const References_1406A07D0& t)
    {
        nSize = 0;
        pData = reinterpret_cast<SharedPtr_1404D9940*>(aRoom);
        nCapacity = 16;
        bNotOwned = 1;
        const SharedPtr_1404D9940* pFirst = t.pData;
        const SharedPtr_1404D9940* const pLast = t.pData + t.nSize;
        const unsigned long long nCount = pLast - pFirst;
        if (nCount != 0)
        {
            SharedPtr_1404D9940* pTo = pData;
            if (nCount > 16)
            {
                pTo = static_cast<SharedPtr_1404D9940*>(sub_0000000140B3AC60()->Allocate(nCount * sizeof(SharedPtr_1404D9940), 16));
                pData = pTo;
                nCapacity = nCount;
                bNotOwned = 0;
            }
            Copy1(pFirst, pLast, pTo);
            nSize = nCount;
        }
    }
    __forceinline References_1406A07D0(References_1406A07D0&& t) : References_1406A07D0()
    {
        sub_0000000140510310(reinterpret_cast<Member38_14050F630*>(this), reinterpret_cast<Member38_14050F630*>(&t));
    }
    ~References_1406A07D0();
    __forceinline SharedPtr_1404D9940* Allocate(unsigned long long n)
    {
        SharedPtr_1404D9940* const p = static_cast<SharedPtr_1404D9940*>(sub_0000000140B3AC60()->Allocate(n * sizeof(SharedPtr_1404D9940), 16));
        pData = p;
        nCapacity = n;
        bNotOwned = 0;
        return p;
    }
};
struct Component_1406A07D0
{
    References_1406A07D0 tReferences;               // 0x00
};
struct Record_14069FE40;
void sub_000000014069FE40(Record_14069FE40* pFirst, Record_14069FE40* pLast);   // 0x000000014069FE40
struct Record_1406A0ED0;
Record_1406A0ED0* sub_00000001406A0ED0_MoveRange(void*, Record_1406A0ED0* pFirst, Record_1406A0ED0* pLast, Record_1406A0ED0* pDest);   // 0x00000001406A0ED0

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_1406A07D0>
{
public:
    typedef Component_1406A07D0 value_type;
    allocator() {}
    Component_1406A07D0* allocate(size_t n) { return static_cast<Component_1406A07D0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_1406A07D0), alignof(Component_1406A07D0))); }
    void deallocate(Component_1406A07D0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline void std::_Destroy_range(Component_1406A07D0* pFirst, Component_1406A07D0* const pLast, std::allocator<Component_1406A07D0>&) noexcept
{
    sub_000000014069FE40(reinterpret_cast<Record_14069FE40*>(pFirst), reinterpret_cast<Record_14069FE40*>(pLast));
}
template<> __forceinline Component_1406A07D0* std::vector<Component_1406A07D0>::_Umove(Component_1406A07D0* pFirst, Component_1406A07D0* pLast, Component_1406A07D0* pTo)
{
    return reinterpret_cast<Component_1406A07D0*>(sub_00000001406A0ED0_MoveRange(nullptr, reinterpret_cast<Record_1406A0ED0*>(pFirst), reinterpret_cast<Record_1406A0ED0*>(pLast), reinterpret_cast<Record_1406A0ED0*>(pTo)));
}
template<> [[noreturn]] void std::vector<Component_1406A07D0>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x00000001406A07D0
template Component_1406A07D0* std::vector<Component_1406A07D0>::_Emplace_reallocate<Component_1406A07D0>(Component_1406A07D0* const pWhere, Component_1406A07D0&& tValue);
