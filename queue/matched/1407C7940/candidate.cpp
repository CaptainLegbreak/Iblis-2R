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
struct Inner_1404B0A80
{
    void* aData[0x58 / 8];

    Inner_1404B0A80(Inner_1404B0A80&& tOther);   // 0x00000001404B0A80
};
struct Vector3 { float x, y, z; };
struct Record_1407C7940
{
    String_14025D300 tPath;    // 0x000
    Inner_1404B0A80 tName;     // 0x0B8
    Vector3 tValue;            // 0x110
    int nValue;                // 0x11C
    bool bValue;               // 0x120
    Record_1407C7940(const Record_1407C7940&);
    Record_1407C7940(Record_1407C7940&&) = default;
};

struct Record;
Record* sub_00000001407C8AF0(void*, const Record*, const Record*, Record*);   // 0x00000001407C8AF0
void sub_00000001407C8A40(void*, const Record*, const Record*, Record*);   // 0x00000001407C8A40
struct Element_1407C89B0;
struct Vector_1407C89B0;
void sub_00000001407C89B0(Vector_1407C89B0*, Element_1407C89B0*, unsigned long long, unsigned long long);   // 0x00000001407C89B0
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_1407C7940>
{
public:
    typedef Record_1407C7940 value_type;
    allocator() {}
    Record_1407C7940* allocate(size_t n) { return static_cast<Record_1407C7940*>(sub_000000014066C7B0()->Allocate(n * sizeof(Record_1407C7940), alignof(Record_1407C7940))); }
    void deallocate(Record_1407C7940* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Record_1407C7940* std::vector<Record_1407C7940>::_Umove(Record_1407C7940* pFirst, Record_1407C7940* pLast, Record_1407C7940* pTo) { return (Record_1407C7940*)sub_00000001407C8AF0(nullptr, (const Record*)(pFirst), (const Record*)(pLast), (Record*)(pTo)); }
template<> __forceinline void std::vector<Record_1407C7940>::_Umove_if_noexcept(Record_1407C7940* pFirst, Record_1407C7940* pLast, Record_1407C7940* pTo) { sub_00000001407C8A40((void*)(this), (const Record*)(pFirst), (const Record*)(pLast), (Record*)(pTo)); }
template<> __forceinline void std::vector<Record_1407C7940>::_Change_array(Record_1407C7940* const pNew, const size_t nSize, const size_t nCapacity) { sub_00000001407C89B0((Vector_1407C89B0*)(this), (Element_1407C89B0*)(pNew), (unsigned long long)(nSize), (unsigned long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<Record_1407C7940>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// The growth is inlined in the original; the compiler's own choice here is a call.
template<> template<> __forceinline Record_1407C7940* std::vector<Record_1407C7940>::_Emplace_reallocate<Record_1407C7940>(Record_1407C7940* const pWhere, Record_1407C7940&& tValue)
{
    Record_1407C7940*& pFirst = _Mypair._Myval2._Myfirst;
    Record_1407C7940*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Record_1407C7940* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Record_1407C7940>>::construct(_Getal(), pNew + nWhere, std::forward<Record_1407C7940>(tValue));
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
// 0x00000001407C7940
std::vector<Record_1407C7940>::emplace_back<Record_1407C7940>(Record_1407C7940&& tValue);
