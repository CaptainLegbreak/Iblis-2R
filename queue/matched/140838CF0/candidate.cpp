// std::vector<T>::emplace_back with the game's allocator, its growth inlined.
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

struct String_1402A5050
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10  top bit: pData is the local buffer
    char aBuffer[0xA0];                         // 0x18

    String_1402A5050(const String_1402A5050& tOther);
    String_1402A5050(String_1402A5050&& tOther);   // 0x00000001402A5050
    ~String_1402A5050();
};
struct Named_140838CF0
{
    String_1402A5050 tName;                 // 0x00
    int nB8;                                // 0xB8
    unsigned char nBC;                      // 0xBC
};

struct Record_140839F40;
Record_140839F40* sub_0000000140839F40(void*, Record_140839F40*, Record_140839F40*, Record_140839F40*);   // 0x0000000140839F40
struct Element_140839ED0;
void sub_0000000140839ED0(void*, const Element_140839ED0*, const Element_140839ED0*, Element_140839ED0*);   // 0x0000000140839ED0
struct Element_140839E00;
struct Vector_140839E00
{
    void Adopt(Element_140839E00*, unsigned long long, unsigned long long);   // 0x0000000140839E00
};
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Named_140838CF0>
{
public:
    typedef Named_140838CF0 value_type;
    allocator() {}
    Named_140838CF0* allocate(size_t n) { return static_cast<Named_140838CF0*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Named_140838CF0), alignof(Named_140838CF0))); }
    void deallocate(Named_140838CF0* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Named_140838CF0* std::vector<Named_140838CF0>::_Umove(Named_140838CF0* pFirst, Named_140838CF0* pLast, Named_140838CF0* pTo) { return (Named_140838CF0*)sub_0000000140839F40(nullptr, (Record_140839F40*)(pFirst), (Record_140839F40*)(pLast), (Record_140839F40*)(pTo)); }
template<> __forceinline void std::vector<Named_140838CF0>::_Umove_if_noexcept(Named_140838CF0* pFirst, Named_140838CF0* pLast, Named_140838CF0* pTo) { sub_0000000140839ED0(nullptr, (const Element_140839ED0*)(pFirst), (const Element_140839ED0*)(pLast), (Element_140839ED0*)(pTo)); }
template<> __forceinline void std::vector<Named_140838CF0>::_Change_array(Named_140838CF0* const pNew, const size_t nSize, const size_t nCapacity) { ((Vector_140839E00*)this)->Adopt((Element_140839E00*)pNew, nSize, nCapacity); }
template<> [[noreturn]] void std::vector<Named_140838CF0>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// The growth is inlined in the original; the compiler's own choice here is a call.
template<> template<> __forceinline Named_140838CF0* std::vector<Named_140838CF0>::_Emplace_reallocate<Named_140838CF0>(Named_140838CF0* const pWhere, Named_140838CF0&& tValue)
{
    Named_140838CF0*& pFirst = _Mypair._Myval2._Myfirst;
    Named_140838CF0*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Named_140838CF0* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Named_140838CF0>>::construct(_Getal(), pNew + nWhere, std::forward<Named_140838CF0>(tValue));
    if (pWhere == pLast)
        _Umove_if_noexcept(pFirst, pLast, pNew);
    else
    {
        _Umove(pFirst, pWhere, pNew);
        _Umove(pWhere, pLast, pNew + nWhere + 1);
    }
    _Change_array(pNew, nNewSize, nNewCapacity);
    return pNew + nWhere;
}

template decltype(auto)
// 0x0000000140838CF0
std::vector<Named_140838CF0>::emplace_back<Named_140838CF0>(Named_140838CF0&& tValue);
