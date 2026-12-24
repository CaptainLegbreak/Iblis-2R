// Microsoft's std::vector<T>::_Emplace_reallocate, with the game's allocator: grows the vector and puts the new element in place.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>

// The game's allocator object: Allocate is its second function, Free its fifth.
struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct StringView_1401F2B60;
struct String_1401F2B60;
String_1401F2B60* sub_00000001401F2B60(String_1401F2B60* pString, const StringView_1401F2B60* pSource);   // 0x00000001401F2B60
template <class T> struct OneMember { T v; };
// A string that owns its storage unless the capacity is negative.
struct Inner_1404B0A80
{
    char* pData;                 // 0x00
    unsigned long long nSize;    // 0x08
    long long nCapacity;         // 0x10
    char aBuffer[0x40];          // 0x18

    Inner_1404B0A80(Inner_1404B0A80&& tOther);   // 0x00000001404B0A80
    Inner_1404B0A80(const Inner_1404B0A80& tOther) { sub_00000001401F2B60(reinterpret_cast<String_1401F2B60*>(this), reinterpret_cast<const StringView_1401F2B60*>(&tOther)); }
    ~Inner_1404B0A80()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Inner_1404B0A80>
{
public:
    typedef Inner_1404B0A80 value_type;
    allocator() {}
    Inner_1404B0A80* allocate(size_t n) { return static_cast<Inner_1404B0A80*>(sub_000000014066C7B0()->Allocate(n * sizeof(Inner_1404B0A80), alignof(Inner_1404B0A80))); }
    void deallocate(Inner_1404B0A80* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Inner_1404B0A80* std::vector<Inner_1404B0A80>::_Umove(Inner_1404B0A80* pFirst, Inner_1404B0A80* pLast, Inner_1404B0A80* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Inner_1404B0A80>::_Umove_if_noexcept(Inner_1404B0A80* pFirst, Inner_1404B0A80* pLast, Inner_1404B0A80* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Inner_1404B0A80>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Inner_1404B0A80>::_Change_array(Inner_1404B0A80* const pNew, const size_t nSize, const size_t nCapacity)
{
    Inner_1404B0A80*& pFirst = _Mypair._Myval2._Myfirst;
    Inner_1404B0A80*& pLast = _Mypair._Myval2._Mylast;
    Inner_1404B0A80*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Inner_1404B0A80>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x000000014084E050
template Inner_1404B0A80* std::vector<Inner_1404B0A80>::_Emplace_reallocate<Inner_1404B0A80>(Inner_1404B0A80* const pWhere, Inner_1404B0A80&& tValue);
