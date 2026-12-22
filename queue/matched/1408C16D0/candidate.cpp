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
struct Named_1408C16D0
{
    String_1402A5050 tName;                 // 0x00
    unsigned char nB8;                      // 0xB8
};

struct Entry_1408C48A0;
Entry_1408C48A0* sub_00000001408C48A0(void*, const Entry_1408C48A0*, const Entry_1408C48A0*, Entry_1408C48A0*);   // 0x00000001408C48A0
struct Element_00000001408B7CD0;
void sub_00000001408B7CD0(void*, const Element_00000001408B7CD0*, const Element_00000001408B7CD0*, Element_00000001408B7CD0*);   // 0x00000001408B7CD0
struct Element_140839E00;
struct Vector_140839E00
{
    void Adopt(Element_140839E00*, unsigned long long, unsigned long long);   // 0x0000000140839E00
};
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Named_1408C16D0>
{
public:
    typedef Named_1408C16D0 value_type;
    allocator() {}
    Named_1408C16D0* allocate(size_t n) { return static_cast<Named_1408C16D0*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Named_1408C16D0), alignof(Named_1408C16D0))); }
    void deallocate(Named_1408C16D0* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Named_1408C16D0* std::vector<Named_1408C16D0>::_Umove(Named_1408C16D0* pFirst, Named_1408C16D0* pLast, Named_1408C16D0* pTo) { return (Named_1408C16D0*)sub_00000001408C48A0(nullptr, (const Entry_1408C48A0*)(pFirst), (const Entry_1408C48A0*)(pLast), (Entry_1408C48A0*)(pTo)); }
template<> __forceinline void std::vector<Named_1408C16D0>::_Umove_if_noexcept(Named_1408C16D0* pFirst, Named_1408C16D0* pLast, Named_1408C16D0* pTo) { sub_00000001408B7CD0(nullptr, (const Element_00000001408B7CD0*)(pFirst), (const Element_00000001408B7CD0*)(pLast), (Element_00000001408B7CD0*)(pTo)); }
template<> __forceinline void std::vector<Named_1408C16D0>::_Change_array(Named_1408C16D0* const pNew, const size_t nSize, const size_t nCapacity) { ((Vector_140839E00*)this)->Adopt((Element_140839E00*)pNew, nSize, nCapacity); }
template<> [[noreturn]] void std::vector<Named_1408C16D0>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// The growth is inlined in the original; the compiler's own choice here is a call.
template<> template<> __forceinline Named_1408C16D0* std::vector<Named_1408C16D0>::_Emplace_reallocate<Named_1408C16D0>(Named_1408C16D0* const pWhere, Named_1408C16D0&& tValue)
{
    Named_1408C16D0*& pFirst = _Mypair._Myval2._Myfirst;
    Named_1408C16D0*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Named_1408C16D0* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Named_1408C16D0>>::construct(_Getal(), pNew + nWhere, std::forward<Named_1408C16D0>(tValue));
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
// 0x00000001408C16D0
std::vector<Named_1408C16D0>::emplace_back<Named_1408C16D0>(Named_1408C16D0&& tValue);
