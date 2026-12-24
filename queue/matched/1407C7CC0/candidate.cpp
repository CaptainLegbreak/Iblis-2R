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

struct String_1400357E0;
struct View_1400F2880;
String_1400357E0* sub_00000001400F2880(String_1400357E0*, const View_1400F2880*);   // 0x00000001400F2880
struct String_14025D300
{
    void* aData[0xB8 / 8];

    String_14025D300(String_14025D300&& other);   // 0x000000014025D300
    String_14025D300(const String_14025D300& tOther) { sub_00000001400F2880((String_1400357E0*)(this), (const View_1400F2880*)(&tOther)); }
};
struct Record_1407C8F60
{
    String_14025D300 tPath;    // 0x00
    int nFirst;                // 0xB8
    int nSecond;               // 0xBC
    int nThird;                // 0xC0
    bool bFirst;               // 0xC4
    bool bSecond;              // 0xC5
    bool bThird;               // 0xC6
};

struct Record_1407C8F60;
Record_1407C8F60* sub_00000001407C8F60(void*, Record_1407C8F60*, Record_1407C8F60*, Record_1407C8F60*);   // 0x00000001407C8F60
struct Element_1407C8EC0;
void sub_00000001407C8EC0(void*, const Element_1407C8EC0*, const Element_1407C8EC0*, Element_1407C8EC0*);   // 0x00000001407C8EC0
struct Element_1407C8E00;
struct Vector_1407C8E00;
void sub_00000001407C8E00(Vector_1407C8E00*, Element_1407C8E00*, unsigned long long, unsigned long long);   // 0x00000001407C8E00
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_1407C8F60>
{
public:
    typedef Record_1407C8F60 value_type;
    allocator() {}
    Record_1407C8F60* allocate(size_t n) { return static_cast<Record_1407C8F60*>(sub_000000014066C7B0()->Allocate(n * sizeof(Record_1407C8F60), alignof(Record_1407C8F60))); }
    void deallocate(Record_1407C8F60* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Record_1407C8F60* std::vector<Record_1407C8F60>::_Umove(Record_1407C8F60* pFirst, Record_1407C8F60* pLast, Record_1407C8F60* pTo) { return (Record_1407C8F60*)sub_00000001407C8F60(nullptr, (Record_1407C8F60*)(pFirst), (Record_1407C8F60*)(pLast), (Record_1407C8F60*)(pTo)); }
template<> __forceinline void std::vector<Record_1407C8F60>::_Umove_if_noexcept(Record_1407C8F60* pFirst, Record_1407C8F60* pLast, Record_1407C8F60* pTo) { sub_00000001407C8EC0(nullptr, (const Element_1407C8EC0*)(pFirst), (const Element_1407C8EC0*)(pLast), (Element_1407C8EC0*)(pTo)); }
template<> __forceinline void std::vector<Record_1407C8F60>::_Change_array(Record_1407C8F60* const pNew, const size_t nSize, const size_t nCapacity) { sub_00000001407C8E00((Vector_1407C8E00*)(this), (Element_1407C8E00*)(pNew), (unsigned long long)(nSize), (unsigned long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<Record_1407C8F60>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// The growth is inlined in the original; the compiler's own choice here is a call.
template<> template<> __forceinline Record_1407C8F60* std::vector<Record_1407C8F60>::_Emplace_reallocate<Record_1407C8F60>(Record_1407C8F60* const pWhere, Record_1407C8F60&& tValue)
{
    Record_1407C8F60*& pFirst = _Mypair._Myval2._Myfirst;
    Record_1407C8F60*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Record_1407C8F60* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Record_1407C8F60>>::construct(_Getal(), pNew + nWhere, std::forward<Record_1407C8F60>(tValue));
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
// 0x00000001407C7CC0
std::vector<Record_1407C8F60>::emplace_back<Record_1407C8F60>(Record_1407C8F60&& tValue);
