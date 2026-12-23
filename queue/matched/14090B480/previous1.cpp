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

struct StringView_1404D4AF0;
struct String_1404D4AF0;
String_1404D4AF0* sub_00000001404D4AF0(String_1404D4AF0*, const StringView_1404D4AF0*);   // 0x00000001404D4AF0
struct Text
{
    void* aData[0x98 / 8];
    Text(const Text& tOther) { sub_00000001404D4AF0((String_1404D4AF0*)(this), (const StringView_1404D4AF0*)(&tOther)); }
};
struct Block { float a[8]; };
struct Record_14090B480
{
    Block tBlock;       // 0x00
    void* pValue;       // 0x20
    Text tText;         // 0x28
    int nFirst;         // 0xC0
    int nSecond;        // 0xC4
    int nThird;         // 0xC8
    int nFourth;        // 0xCC
    bool bValue;        // 0xD0
    Record_14090B480(const Record_14090B480&) = default;
    Record_14090B480(Record_14090B480&&);
    ~Record_14090B480();
};

struct Record_1405B6F00;
void sub_00000001405B6F00(Record_1405B6F00*, Record_1405B6F00*);   // 0x00000001405B6F00
struct Object_1405A24B0;
Object_1405A24B0* sub_00000001405A24B0(Object_1405A24B0*, const Object_1405A24B0*);   // 0x00000001405A24B0
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_14090B480>
{
public:
    typedef Record_14090B480 value_type;
    allocator() {}
    Record_14090B480* allocate(size_t n) { return static_cast<Record_14090B480*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Record_14090B480), alignof(Record_14090B480))); }
    void deallocate(Record_14090B480* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline void std::_Destroy_range<std::allocator<Record_14090B480>>(Record_14090B480* pFirst, Record_14090B480* const pLast, std::allocator<Record_14090B480>&) { sub_00000001405B6F00((Record_1405B6F00*)(pFirst), (Record_1405B6F00*)(pLast)); }
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<Record_14090B480>>::construct<Record_14090B480, Record_14090B480>(std::allocator<Record_14090B480>& tAllocator, Record_14090B480* const pWhere, Record_14090B480&& tValue) { sub_00000001405A24B0((Object_1405A24B0*)(pWhere), (const Object_1405A24B0*)(&tValue)); }
template<> __forceinline Record_14090B480* std::vector<Record_14090B480>::_Umove(Record_14090B480* pFirst, Record_14090B480* pLast, Record_14090B480* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Record_14090B480>::_Umove_if_noexcept(Record_14090B480* pFirst, Record_14090B480* pLast, Record_14090B480* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Record_14090B480>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Record_14090B480>::_Change_array(Record_14090B480* const pNew, const size_t nSize, const size_t nCapacity)
{
    Record_14090B480*& pFirst = _Mypair._Myval2._Myfirst;
    Record_14090B480*& pLast = _Mypair._Myval2._Mylast;
    Record_14090B480*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Record_14090B480>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x000000014090B480
template Record_14090B480* std::vector<Record_14090B480>::_Emplace_reallocate<Record_14090B480>(Record_14090B480* const pWhere, Record_14090B480&& tValue);
