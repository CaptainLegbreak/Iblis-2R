// std::vector<T>::emplace_back with the game's allocator, its growth inlined.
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

struct String_14025D300
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10  top bit: pData is the local buffer
    char aBuffer[0xA0];                         // 0x18

    String_14025D300(const String_14025D300& tOther);
    String_14025D300(String_14025D300&& tOther);   // 0x000000014025D300
    ~String_14025D300();
};
struct Named_1407C7B30
{
    String_14025D300 tName;                 // 0x00
    int nB8;                                // 0xB8
    unsigned char nBC;                      // 0xBC
};

struct Record_1407C8D80;
Record_1407C8D80* sub_00000001407C8D80(void*, Record_1407C8D80*, Record_1407C8D80*, Record_1407C8D80*);   // 0x00000001407C8D80
struct Element_1407C8D10;
void sub_00000001407C8D10(void*, const Element_1407C8D10*, const Element_1407C8D10*, Element_1407C8D10*);   // 0x00000001407C8D10
struct Element_1407C8C40;
struct Vector_1407C8C40
{
    void Adopt(Element_1407C8C40*, unsigned long long, unsigned long long);   // 0x00000001407C8C40
};
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Named_1407C7B30>
{
public:
    typedef Named_1407C7B30 value_type;
    allocator() {}
    Named_1407C7B30* allocate(size_t n) { return static_cast<Named_1407C7B30*>(sub_000000014066C7B0()->Allocate(n * sizeof(Named_1407C7B30), alignof(Named_1407C7B30))); }
    void deallocate(Named_1407C7B30* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Named_1407C7B30* std::vector<Named_1407C7B30>::_Umove(Named_1407C7B30* pFirst, Named_1407C7B30* pLast, Named_1407C7B30* pTo) { return (Named_1407C7B30*)sub_00000001407C8D80(nullptr, (Record_1407C8D80*)(pFirst), (Record_1407C8D80*)(pLast), (Record_1407C8D80*)(pTo)); }
template<> __forceinline void std::vector<Named_1407C7B30>::_Umove_if_noexcept(Named_1407C7B30* pFirst, Named_1407C7B30* pLast, Named_1407C7B30* pTo) { sub_00000001407C8D10(nullptr, (const Element_1407C8D10*)(pFirst), (const Element_1407C8D10*)(pLast), (Element_1407C8D10*)(pTo)); }
template<> __forceinline void std::vector<Named_1407C7B30>::_Change_array(Named_1407C7B30* const pNew, const size_t nSize, const size_t nCapacity) { ((Vector_1407C8C40*)this)->Adopt((Element_1407C8C40*)pNew, nSize, nCapacity); }
template<> [[noreturn]] void std::vector<Named_1407C7B30>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// The growth is inlined in the original; the compiler's own choice here is a call.
template<> template<> __forceinline Named_1407C7B30* std::vector<Named_1407C7B30>::_Emplace_reallocate<Named_1407C7B30>(Named_1407C7B30* const pWhere, Named_1407C7B30&& tValue)
{
    Named_1407C7B30*& pFirst = _Mypair._Myval2._Myfirst;
    Named_1407C7B30*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Named_1407C7B30* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Named_1407C7B30>>::construct(_Getal(), pNew + nWhere, std::forward<Named_1407C7B30>(tValue));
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
// 0x00000001407C7B30
std::vector<Named_1407C7B30>::emplace_back<Named_1407C7B30>(Named_1407C7B30&& tValue);
