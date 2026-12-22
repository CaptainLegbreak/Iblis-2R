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
    ~Inner_14051EDB0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Inner_14051EDB0>
{
public:
    typedef Inner_14051EDB0 value_type;
    allocator() {}
    Inner_14051EDB0* allocate(size_t n) { return static_cast<Inner_14051EDB0*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Inner_14051EDB0), alignof(Inner_14051EDB0))); }
    void deallocate(Inner_14051EDB0* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Inner_14051EDB0* std::vector<Inner_14051EDB0>::_Umove(Inner_14051EDB0* pFirst, Inner_14051EDB0* pLast, Inner_14051EDB0* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Inner_14051EDB0>::_Umove_if_noexcept(Inner_14051EDB0* pFirst, Inner_14051EDB0* pLast, Inner_14051EDB0* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Inner_14051EDB0>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Inner_14051EDB0>::_Change_array(Inner_14051EDB0* const pNew, const size_t nSize, const size_t nCapacity)
{
    Inner_14051EDB0*& pFirst = _Mypair._Myval2._Myfirst;
    Inner_14051EDB0*& pLast = _Mypair._Myval2._Mylast;
    Inner_14051EDB0*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Inner_14051EDB0>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x00000001408BF550
template Inner_14051EDB0* std::vector<Inner_14051EDB0>::_Emplace_reallocate<Inner_14051EDB0>(Inner_14051EDB0* const pWhere, Inner_14051EDB0&& tValue);
