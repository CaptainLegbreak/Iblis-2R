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
struct String_1400357E0;
String_1400357E0* sub_0000000140172BD0(String_1400357E0*, String_1400357E0*);   // 0x0000000140172BD0
struct StringView_1404DA380;
struct String_1404DA380;
String_1404DA380* sub_00000001404DA380(String_1404DA380*, const StringView_1404DA380*);   // 0x00000001404DA380
struct Name
{
    char* pData;                 // 0x00
    unsigned long long nSize;    // 0x08
    long long nCapacity;         // 0x10
    char aBuffer[0x30];          // 0x18

    Name(Name&& tOther) { sub_0000000140172BD0((String_1400357E0*)(this), (String_1400357E0*)(&tOther)); }
    Name(const Name& tOther) { sub_00000001404DA380((String_1404DA380*)(this), (const StringView_1404DA380*)(&tOther)); }
    ~Name()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
struct Vector3 { float x, y, z; };
struct Element_14068C640
{
    Name tName;       // 0x00
    Vector3 tFirst;   // 0x48
    Vector3 tSecond;  // 0x54
};

struct Element_14068C640;
Element_14068C640* sub_000000014068C640(void*, Element_14068C640*, Element_14068C640*, Element_14068C640*);   // 0x000000014068C640
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_14068C640>
{
public:
    typedef Element_14068C640 value_type;
    allocator() {}
    Element_14068C640* allocate(size_t n) { return static_cast<Element_14068C640*>(sub_000000014066C7B0()->Allocate(n * sizeof(Element_14068C640), alignof(Element_14068C640))); }
    void deallocate(Element_14068C640* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Element_14068C640* std::vector<Element_14068C640>::_Umove(Element_14068C640* pFirst, Element_14068C640* pLast, Element_14068C640* pTo) { return (Element_14068C640*)sub_000000014068C640(nullptr, (Element_14068C640*)(pFirst), (Element_14068C640*)(pLast), (Element_14068C640*)(pTo)); }
template<> __forceinline void std::vector<Element_14068C640>::_Umove_if_noexcept(Element_14068C640* pFirst, Element_14068C640* pLast, Element_14068C640* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Element_14068C640>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Element_14068C640>::_Change_array(Element_14068C640* const pNew, const size_t nSize, const size_t nCapacity)
{
    Element_14068C640*& pFirst = _Mypair._Myval2._Myfirst;
    Element_14068C640*& pLast = _Mypair._Myval2._Mylast;
    Element_14068C640*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Element_14068C640>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x000000014068C410
template Element_14068C640* std::vector<Element_14068C640>::_Emplace_reallocate<Element_14068C640>(Element_14068C640* const pWhere, Element_14068C640&& tValue);
