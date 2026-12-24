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

struct StringView_1404883D0;
struct String_1404883D0;
String_1404883D0* sub_00000001404883D0(String_1404883D0*, const StringView_1404883D0*);   // 0x00000001404883D0
struct Text
{
    void* aData[0x98 / 8];
    Text(const Text& tOther) { sub_00000001404883D0((String_1404883D0*)(this), (const StringView_1404883D0*)(&tOther)); }
};
struct Vector3 { float x, y, z; };
struct Block { float a[8]; };
struct Record_140899BE0
{
    Block tBlock;       // 0x00
    void* pValue;       // 0x20
    Text tText;         // 0x28
    Vector3 tFirst;     // 0xC0
    Vector3 tSecond;    // 0xCC
    int nValue;         // 0xD8
    Record_140899BE0(const Record_140899BE0&) = default;
    Record_140899BE0(Record_140899BE0&&);
    ~Record_140899BE0();
};

struct Record_1405483D0;
void sub_00000001405483D0(Record_1405483D0*, Record_1405483D0*);   // 0x00000001405483D0
struct Object_140533A60;
Object_140533A60* sub_0000000140533A60(Object_140533A60*, const Object_140533A60*);   // 0x0000000140533A60
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_140899BE0>
{
public:
    typedef Record_140899BE0 value_type;
    allocator() {}
    Record_140899BE0* allocate(size_t n) { return static_cast<Record_140899BE0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Record_140899BE0), alignof(Record_140899BE0))); }
    void deallocate(Record_140899BE0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline void std::_Destroy_range<std::allocator<Record_140899BE0>>(Record_140899BE0* pFirst, Record_140899BE0* const pLast, std::allocator<Record_140899BE0>&) { sub_00000001405483D0((Record_1405483D0*)(pFirst), (Record_1405483D0*)(pLast)); }
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<Record_140899BE0>>::construct<Record_140899BE0, Record_140899BE0>(std::allocator<Record_140899BE0>& tAllocator, Record_140899BE0* const pWhere, Record_140899BE0&& tValue) { sub_0000000140533A60((Object_140533A60*)(pWhere), (const Object_140533A60*)(&tValue)); }
template<> __forceinline Record_140899BE0* std::vector<Record_140899BE0>::_Umove(Record_140899BE0* pFirst, Record_140899BE0* pLast, Record_140899BE0* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Record_140899BE0>::_Umove_if_noexcept(Record_140899BE0* pFirst, Record_140899BE0* pLast, Record_140899BE0* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Record_140899BE0>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Record_140899BE0>::_Change_array(Record_140899BE0* const pNew, const size_t nSize, const size_t nCapacity)
{
    Record_140899BE0*& pFirst = _Mypair._Myval2._Myfirst;
    Record_140899BE0*& pLast = _Mypair._Myval2._Mylast;
    Record_140899BE0*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Record_140899BE0>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x0000000140899BE0
template Record_140899BE0* std::vector<Record_140899BE0>::_Emplace_reallocate<Record_140899BE0>(Record_140899BE0* const pWhere, Record_140899BE0&& tValue);
