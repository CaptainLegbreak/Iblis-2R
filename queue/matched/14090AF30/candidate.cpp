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

    SharedRef16(const SharedRef16& t) : p(t.p)
    {
        if (p)
            _InterlockedExchangeAdd16(&p->nRefs, 1);
    }
    SharedRef16(SharedRef16&& t) : p(t.p) { t.p = nullptr; }
    ~SharedRef16();
};
struct String_140035890;
struct View_140111C30;
String_140035890* sub_0000000140111C30(String_140035890*, const View_140111C30*);   // 0x0000000140111C30
struct String_1402A5050
{
    void* aData[0xB8 / 8];

    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
    String_1402A5050(const String_1402A5050& tOther) { sub_0000000140111C30((String_140035890*)(this), (const View_140111C30*)(&tOther)); }
};
struct Vector3 { float x, y, z; };
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct StringView_140237810;
struct String_140237810;
String_140237810* sub_0000000140237810(String_140237810* pString, const StringView_140237810* pSource);   // 0x0000000140237810
template <class T> struct OneMember { T v; };
// A string that owns its storage unless the capacity is negative.
struct Inner_14051EDB0
{
    char* pData;                 // 0x00
    unsigned long long nSize;    // 0x08
    long long nCapacity;         // 0x10
    char aBuffer[0x40];          // 0x18

    Inner_14051EDB0(Inner_14051EDB0&& tOther);   // 0x000000014051EDB0
    Inner_14051EDB0(const Inner_14051EDB0& tOther) { sub_0000000140237810(reinterpret_cast<String_140237810*>(this), reinterpret_cast<const StringView_140237810*>(&tOther)); }
};
struct Object_1405A1CA0 { void* a[0x160 / 8]; ~Object_1405A1CA0(); };   // 0x00000001405A1CA0
struct Block { float a[4]; };
struct Record_14090AF30
{
    Vector3 tFirst;            // 0x000
    Vector3 tSecond;           // 0x00C
    String_1402A5050 tPath;    // 0x018
    int nFirst;                // 0x0D0
    SharedRef tObject;         // 0x0D8
    Inner_14051EDB0 tName;     // 0x0E8
    Block tBlock;              // 0x140
    int nSecond;               // 0x150
    int nThird;                // 0x154
    bool bValue;               // 0x158
    Record_14090AF30(const Record_14090AF30&) = default;
    Record_14090AF30(Record_14090AF30&&);
    ~Record_14090AF30() { reinterpret_cast<Object_1405A1CA0*>(this)->~Object_1405A1CA0(); }
};

struct Element_14059E890
{
    unsigned char aData[0x160];

    Element_14059E890(const Element_14059E890& tOther);   // 0x00000001405A1BD0
};
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_14090AF30>
{
public:
    typedef Record_14090AF30 value_type;
    allocator() {}
    Record_14090AF30* allocate(size_t n) { return static_cast<Record_14090AF30*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Record_14090AF30), alignof(Record_14090AF30))); }
    void deallocate(Record_14090AF30* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<Record_14090AF30>>::construct<Record_14090AF30, Record_14090AF30>(std::allocator<Record_14090AF30>& tAllocator, Record_14090AF30* const pWhere, Record_14090AF30&& tValue) { ::new (static_cast<void*>(pWhere)) Element_14059E890(reinterpret_cast<const Element_14059E890&>(tValue)); }
template<> __forceinline Record_14090AF30* std::vector<Record_14090AF30>::_Umove(Record_14090AF30* pFirst, Record_14090AF30* pLast, Record_14090AF30* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Record_14090AF30>::_Umove_if_noexcept(Record_14090AF30* pFirst, Record_14090AF30* pLast, Record_14090AF30* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Record_14090AF30>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Record_14090AF30>::_Change_array(Record_14090AF30* const pNew, const size_t nSize, const size_t nCapacity)
{
    Record_14090AF30*& pFirst = _Mypair._Myval2._Myfirst;
    Record_14090AF30*& pLast = _Mypair._Myval2._Mylast;
    Record_14090AF30*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Record_14090AF30>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x000000014090AF30
template Record_14090AF30* std::vector<Record_14090AF30>::_Emplace_reallocate<Record_14090AF30>(Record_14090AF30* const pWhere, Record_14090AF30&& tValue);
