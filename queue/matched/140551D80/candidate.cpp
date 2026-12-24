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
    static void Drop(void* p) { sub_0000000140B3AC60()->Free(p); }
    ~Inner_1404B0A80()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData; sub_0000000140B3AC60()->Free(pMemory);        }
    }
};
struct Vector3 { float x, y, z; };
struct Element_1405525E0
{
    Inner_1404B0A80 tName;   // 0x00
    int nValue;              // 0x58
    Vector3 tValue;          // 0x5C
    bool bValue;
};

struct Element_1405525E0;
Element_1405525E0* sub_00000001405525E0(void*, Element_1405525E0*, Element_1405525E0*, Element_1405525E0*);   // 0x00000001405525E0
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_1405525E0>
{
public:
    typedef Element_1405525E0 value_type;
    allocator() {}
    Element_1405525E0* allocate(size_t n) { return static_cast<Element_1405525E0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Element_1405525E0), alignof(Element_1405525E0))); }
    void deallocate(Element_1405525E0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Element_1405525E0* std::vector<Element_1405525E0>::_Umove(Element_1405525E0* pFirst, Element_1405525E0* pLast, Element_1405525E0* pTo) { return (Element_1405525E0*)sub_00000001405525E0(nullptr, (Element_1405525E0*)(pFirst), (Element_1405525E0*)(pLast), (Element_1405525E0*)(pTo)); }
template<> __forceinline void std::vector<Element_1405525E0>::_Umove_if_noexcept(Element_1405525E0* pFirst, Element_1405525E0* pLast, Element_1405525E0* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Element_1405525E0>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Element_1405525E0>::_Change_array(Element_1405525E0* const pNew, const size_t nSize, const size_t nCapacity)
{
    Element_1405525E0*& pFirst = _Mypair._Myval2._Myfirst;
    Element_1405525E0*& pLast = _Mypair._Myval2._Mylast;
    Element_1405525E0*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Element_1405525E0>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x0000000140551D80
template Element_1405525E0* std::vector<Element_1405525E0>::_Emplace_reallocate<Element_1405525E0>(Element_1405525E0* const pWhere, Element_1405525E0&& tValue);
