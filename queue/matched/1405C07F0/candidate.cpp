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
    static void Drop(void* p) { sub_0000000140BB4BD0()->Free(p); }
    ~Inner_14051EDB0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData; sub_0000000140BB4BD0()->Free(pMemory);        }
    }
};
struct Vector3 { float x, y, z; };
struct Element_1405C1050
{
    Inner_14051EDB0 tName;   // 0x00
    int nValue;              // 0x58
    Vector3 tValue;          // 0x5C
    bool bValue;
};

struct Element_1405C1050;
Element_1405C1050* sub_00000001405C1050(void*, Element_1405C1050*, Element_1405C1050*, Element_1405C1050*);   // 0x00000001405C1050
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_1405C1050>
{
public:
    typedef Element_1405C1050 value_type;
    allocator() {}
    Element_1405C1050* allocate(size_t n) { return static_cast<Element_1405C1050*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Element_1405C1050), alignof(Element_1405C1050))); }
    void deallocate(Element_1405C1050* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Element_1405C1050* std::vector<Element_1405C1050>::_Umove(Element_1405C1050* pFirst, Element_1405C1050* pLast, Element_1405C1050* pTo) { return (Element_1405C1050*)sub_00000001405C1050(nullptr, (Element_1405C1050*)(pFirst), (Element_1405C1050*)(pLast), (Element_1405C1050*)(pTo)); }
template<> __forceinline void std::vector<Element_1405C1050>::_Umove_if_noexcept(Element_1405C1050* pFirst, Element_1405C1050* pLast, Element_1405C1050* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Element_1405C1050>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Element_1405C1050>::_Change_array(Element_1405C1050* const pNew, const size_t nSize, const size_t nCapacity)
{
    Element_1405C1050*& pFirst = _Mypair._Myval2._Myfirst;
    Element_1405C1050*& pLast = _Mypair._Myval2._Mylast;
    Element_1405C1050*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Element_1405C1050>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x00000001405C07F0
template Element_1405C1050* std::vector<Element_1405C1050>::_Emplace_reallocate<Element_1405C1050>(Element_1405C1050* const pWhere, Element_1405C1050&& tValue);
