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
struct Inner_14051EDB0
{
    void* aData[0x58 / 8];

    Inner_14051EDB0(Inner_14051EDB0&& tOther);   // 0x000000014051EDB0
};
struct Vector3 { float x, y, z; };
struct Record_140838B00
{
    String_1402A5050 tPath;    // 0x000
    Inner_14051EDB0 tName;     // 0x0B8
    Vector3 tValue;            // 0x110
    int nValue;                // 0x11C
    bool bValue;               // 0x120
    Record_140838B00(const Record_140838B00&);
    Record_140838B00(Record_140838B00&&) = default;
};

struct Record;
Record* sub_0000000140839CB0(void*, const Record*, const Record*, Record*);   // 0x0000000140839CB0
void sub_0000000140839C00(void*, const Record*, const Record*, Record*);   // 0x0000000140839C00
struct Element_140839B70;
struct Vector_140839B70;
void sub_0000000140839B70(Vector_140839B70*, Element_140839B70*, unsigned long long, unsigned long long);   // 0x0000000140839B70
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_140838B00>
{
public:
    typedef Record_140838B00 value_type;
    allocator() {}
    Record_140838B00* allocate(size_t n) { return static_cast<Record_140838B00*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Record_140838B00), alignof(Record_140838B00))); }
    void deallocate(Record_140838B00* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Record_140838B00* std::vector<Record_140838B00>::_Umove(Record_140838B00* pFirst, Record_140838B00* pLast, Record_140838B00* pTo) { return (Record_140838B00*)sub_0000000140839CB0(nullptr, (const Record*)(pFirst), (const Record*)(pLast), (Record*)(pTo)); }
template<> __forceinline void std::vector<Record_140838B00>::_Umove_if_noexcept(Record_140838B00* pFirst, Record_140838B00* pLast, Record_140838B00* pTo) { sub_0000000140839C00((void*)(this), (const Record*)(pFirst), (const Record*)(pLast), (Record*)(pTo)); }
template<> __forceinline void std::vector<Record_140838B00>::_Change_array(Record_140838B00* const pNew, const size_t nSize, const size_t nCapacity) { sub_0000000140839B70((Vector_140839B70*)(this), (Element_140839B70*)(pNew), (unsigned long long)(nSize), (unsigned long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<Record_140838B00>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// The growth is inlined in the original; the compiler's own choice here is a call.
template<> template<> __forceinline Record_140838B00* std::vector<Record_140838B00>::_Emplace_reallocate<Record_140838B00>(Record_140838B00* const pWhere, Record_140838B00&& tValue)
{
    Record_140838B00*& pFirst = _Mypair._Myval2._Myfirst;
    Record_140838B00*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Record_140838B00* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Record_140838B00>>::construct(_Getal(), pNew + nWhere, std::forward<Record_140838B00>(tValue));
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
// 0x0000000140838B00
std::vector<Record_140838B00>::emplace_back<Record_140838B00>(Record_140838B00&& tValue);
