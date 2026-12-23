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

struct String_140035890;
struct View_140111C30;
String_140035890* sub_0000000140111C30(String_140035890*, const View_140111C30*);   // 0x0000000140111C30
struct String_1402A5050
{
    void* aData[0xB8 / 8];

    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
    String_1402A5050(const String_1402A5050& tOther) { sub_0000000140111C30((String_140035890*)(this), (const View_140111C30*)(&tOther)); }
};
struct Record_14083A120
{
    String_1402A5050 tPath;    // 0x00
    int nFirst;                // 0xB8
    int nSecond;               // 0xBC
    int nThird;                // 0xC0
    bool bFirst;               // 0xC4
    bool bSecond;              // 0xC5
    bool bThird;               // 0xC6
};

struct Record_14083A120;
Record_14083A120* sub_000000014083A120(void*, Record_14083A120*, Record_14083A120*, Record_14083A120*);   // 0x000000014083A120
struct Element_14083A080;
void sub_000000014083A080(void*, const Element_14083A080*, const Element_14083A080*, Element_14083A080*);   // 0x000000014083A080
struct Element_140839FC0;
struct Vector_140839FC0;
void sub_0000000140839FC0(Vector_140839FC0*, Element_140839FC0*, unsigned long long, unsigned long long);   // 0x0000000140839FC0
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_14083A120>
{
public:
    typedef Record_14083A120 value_type;
    allocator() {}
    Record_14083A120* allocate(size_t n) { return static_cast<Record_14083A120*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Record_14083A120), alignof(Record_14083A120))); }
    void deallocate(Record_14083A120* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Record_14083A120* std::vector<Record_14083A120>::_Umove(Record_14083A120* pFirst, Record_14083A120* pLast, Record_14083A120* pTo) { return (Record_14083A120*)sub_000000014083A120(nullptr, (Record_14083A120*)(pFirst), (Record_14083A120*)(pLast), (Record_14083A120*)(pTo)); }
template<> __forceinline void std::vector<Record_14083A120>::_Umove_if_noexcept(Record_14083A120* pFirst, Record_14083A120* pLast, Record_14083A120* pTo) { sub_000000014083A080(nullptr, (const Element_14083A080*)(pFirst), (const Element_14083A080*)(pLast), (Element_14083A080*)(pTo)); }
template<> __forceinline void std::vector<Record_14083A120>::_Change_array(Record_14083A120* const pNew, const size_t nSize, const size_t nCapacity) { sub_0000000140839FC0((Vector_140839FC0*)(this), (Element_140839FC0*)(pNew), (unsigned long long)(nSize), (unsigned long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<Record_14083A120>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// The growth is inlined in the original; the compiler's own choice here is a call.
template<> template<> __forceinline Record_14083A120* std::vector<Record_14083A120>::_Emplace_reallocate<Record_14083A120>(Record_14083A120* const pWhere, Record_14083A120&& tValue)
{
    Record_14083A120*& pFirst = _Mypair._Myval2._Myfirst;
    Record_14083A120*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Record_14083A120* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Record_14083A120>>::construct(_Getal(), pNew + nWhere, std::forward<Record_14083A120>(tValue));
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
// 0x0000000140838E80
std::vector<Record_14083A120>::emplace_back<Record_14083A120>(Record_14083A120&& tValue);
