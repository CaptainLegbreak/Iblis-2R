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
struct String_140035890;
String_140035890* sub_00000001401B0520(String_140035890*, String_140035890*);   // 0x00000001401B0520
struct StringView_140548BD0;
struct String_140548BD0;
String_140548BD0* sub_0000000140548BD0(String_140548BD0*, const StringView_140548BD0*);   // 0x0000000140548BD0
struct Name
{
    char* pData;                 // 0x00
    unsigned long long nSize;    // 0x08
    long long nCapacity;         // 0x10
    char aBuffer[0x30];          // 0x18

    Name(Name&& tOther) { sub_00000001401B0520((String_140035890*)(this), (String_140035890*)(&tOther)); }
    Name(const Name& tOther) { sub_0000000140548BD0((String_140548BD0*)(this), (const StringView_140548BD0*)(&tOther)); }
    ~Name()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
struct Vector3 { float x, y, z; };
struct Element_1406FC270
{
    Name tName;       // 0x00
    Vector3 tFirst;   // 0x48
    Vector3 tSecond;  // 0x54
};

struct Element_1406FC270;
Element_1406FC270* sub_00000001406FC270(void*, Element_1406FC270*, Element_1406FC270*, Element_1406FC270*);   // 0x00000001406FC270
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_1406FC270>
{
public:
    typedef Element_1406FC270 value_type;
    allocator() {}
    Element_1406FC270* allocate(size_t n) { return static_cast<Element_1406FC270*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Element_1406FC270), alignof(Element_1406FC270))); }
    void deallocate(Element_1406FC270* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Element_1406FC270* std::vector<Element_1406FC270>::_Umove(Element_1406FC270* pFirst, Element_1406FC270* pLast, Element_1406FC270* pTo) { return (Element_1406FC270*)sub_00000001406FC270(nullptr, (Element_1406FC270*)(pFirst), (Element_1406FC270*)(pLast), (Element_1406FC270*)(pTo)); }
template<> __forceinline void std::vector<Element_1406FC270>::_Umove_if_noexcept(Element_1406FC270* pFirst, Element_1406FC270* pLast, Element_1406FC270* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Element_1406FC270>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Element_1406FC270>::_Change_array(Element_1406FC270* const pNew, const size_t nSize, const size_t nCapacity)
{
    Element_1406FC270*& pFirst = _Mypair._Myval2._Myfirst;
    Element_1406FC270*& pLast = _Mypair._Myval2._Mylast;
    Element_1406FC270*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Element_1406FC270>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x00000001406FC040
template Element_1406FC270* std::vector<Element_1406FC270>::_Emplace_reallocate<Element_1406FC270>(Element_1406FC270* const pWhere, Element_1406FC270&& tValue);
