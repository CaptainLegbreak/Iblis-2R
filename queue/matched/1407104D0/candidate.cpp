// Microsoft's std::vector<T>::_Emplace_reallocate, with the game's allocator: grows the vector and puts the new element in place.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>

// The game's allocator object: Allocate is its second function, Free its fifth.
struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

#include <intrin.h>
#include <memory>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct RefCount_140548190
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
struct SharedPtr_140548190
{
    void* pObject;                          // 0x00
    RefCount_140548190* pRefCount;          // 0x08

    SharedPtr_140548190(const SharedPtr_140548190& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
};
typedef const SharedPtr_140548190* From_1407104D0;
typedef SharedPtr_140548190* To_1407104D0;
static __forceinline void Copy1(From_1407104D0 pFirst, From_1407104D0 pLast, To_1407104D0 pTo) { for (; pFirst != pLast; ++pFirst, ++pTo) new (static_cast<void*>(pTo)) SharedPtr_140548190(*pFirst); }
static __forceinline To_1407104D0 Copy2(From_1407104D0 pFirst, From_1407104D0 pLast, To_1407104D0 pTo) { while (pFirst != pLast) { new (static_cast<void*>(pTo)) SharedPtr_140548190(*pFirst); ++pTo; ++pFirst; } return pTo; }
static __forceinline To_1407104D0 Copy3(From_1407104D0 pFirst, From_1407104D0 pLast, To_1407104D0 pTo) { const To_1407104D0 pStart = pTo; for (From_1407104D0 p = pFirst; p != pLast; ++p) new (static_cast<void*>(pStart + (p - pFirst))) SharedPtr_140548190(*p); return pTo; }
static __forceinline void Copy4(From_1407104D0 pFirst, From_1407104D0 pLast, To_1407104D0 pTo) { const long long nOffset = (char*)pTo - (const char*)pFirst; for (; pFirst != pLast; ++pFirst) new ((char*)pFirst + nOffset) SharedPtr_140548190(*pFirst); }
static __forceinline void Copy7(From_1407104D0 pFirst, unsigned long long n, To_1407104D0 pTo) { for (unsigned long long i = 0; i < n; ++i) new (static_cast<void*>(pTo + i)) SharedPtr_140548190(pFirst[i]); }
struct Member38_14057E040;
void sub_000000014057ED20(Member38_14057E040* pThis, Member38_14057E040* pRight);   // 0x000000014057ED20
// A vector with room for sixteen references of its own; the top bit of the capacity word says that it uses that room.
struct References_1407104D0
{
    SharedPtr_140548190* pData;             // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    unsigned long long aRoom[32];           // 0x18

    __forceinline References_1407104D0()
    {
        nSize = 0;
        pData = reinterpret_cast<SharedPtr_140548190*>(aRoom);
        nCapacity = 16;
        bNotOwned = 1;
    }
    __forceinline References_1407104D0(const References_1407104D0& t)
    {
        nSize = 0;
        pData = reinterpret_cast<SharedPtr_140548190*>(aRoom);
        nCapacity = 16;
        bNotOwned = 1;
        const SharedPtr_140548190* pFirst = t.pData;
        const SharedPtr_140548190* const pLast = t.pData + t.nSize;
        const unsigned long long nCount = pLast - pFirst;
        if (nCount != 0)
        {
            SharedPtr_140548190* pTo = pData;
            if (nCount > 16)
            {
                pTo = static_cast<SharedPtr_140548190*>(sub_0000000140BB4BD0()->Allocate(nCount * sizeof(SharedPtr_140548190), 16));
                pData = pTo;
                nCapacity = nCount;
                bNotOwned = 0;
            }
            Copy1(pFirst, pLast, pTo);
            nSize = nCount;
        }
    }
    __forceinline References_1407104D0(References_1407104D0&& t) : References_1407104D0()
    {
        sub_000000014057ED20(reinterpret_cast<Member38_14057E040*>(this), reinterpret_cast<Member38_14057E040*>(&t));
    }
    ~References_1407104D0();
    __forceinline SharedPtr_140548190* Allocate(unsigned long long n)
    {
        SharedPtr_140548190* const p = static_cast<SharedPtr_140548190*>(sub_0000000140BB4BD0()->Allocate(n * sizeof(SharedPtr_140548190), 16));
        pData = p;
        nCapacity = n;
        bNotOwned = 0;
        return p;
    }
};
struct Component_1407104D0
{
    References_1407104D0 tReferences;               // 0x00
};
struct Record_14070FB40;
void sub_000000014070FB40(Record_14070FB40* pFirst, Record_14070FB40* pLast);   // 0x000000014070FB40
struct Record_140710BD0;
Record_140710BD0* sub_0000000140710BD0_MoveRange(void*, Record_140710BD0* pFirst, Record_140710BD0* pLast, Record_140710BD0* pDest);   // 0x0000000140710BD0

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_1407104D0>
{
public:
    typedef Component_1407104D0 value_type;
    allocator() {}
    Component_1407104D0* allocate(size_t n) { return static_cast<Component_1407104D0*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Component_1407104D0), alignof(Component_1407104D0))); }
    void deallocate(Component_1407104D0* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline void std::_Destroy_range(Component_1407104D0* pFirst, Component_1407104D0* const pLast, std::allocator<Component_1407104D0>&) noexcept
{
    sub_000000014070FB40(reinterpret_cast<Record_14070FB40*>(pFirst), reinterpret_cast<Record_14070FB40*>(pLast));
}
template<> __forceinline Component_1407104D0* std::vector<Component_1407104D0>::_Umove(Component_1407104D0* pFirst, Component_1407104D0* pLast, Component_1407104D0* pTo)
{
    return reinterpret_cast<Component_1407104D0*>(sub_0000000140710BD0_MoveRange(nullptr, reinterpret_cast<Record_140710BD0*>(pFirst), reinterpret_cast<Record_140710BD0*>(pLast), reinterpret_cast<Record_140710BD0*>(pTo)));
}
template<> [[noreturn]] void std::vector<Component_1407104D0>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x00000001407104D0
template Component_1407104D0* std::vector<Component_1407104D0>::_Emplace_reallocate<Component_1407104D0>(Component_1407104D0* const pWhere, Component_1407104D0&& tValue);
