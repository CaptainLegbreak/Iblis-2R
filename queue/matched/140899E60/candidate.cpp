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
struct Block { float a[8]; };
struct Record_140899E60
{
    Block tBlock;       // 0x00
    void* pValue;       // 0x20
    Text tText;         // 0x28
    int nFirst;         // 0xC0
    int nSecond;        // 0xC4
    int nThird;         // 0xC8
    int nFourth;        // 0xCC
    bool bValue;        // 0xD0
    Record_140899E60(const Record_140899E60&) = default;
    Record_140899E60(Record_140899E60&&);
    ~Record_140899E60();
};

struct Record_140548430;
void sub_0000000140548430(Record_140548430*, Record_140548430*);   // 0x0000000140548430
struct Object_140533B80;
Object_140533B80* sub_0000000140533B80(Object_140533B80*, const Object_140533B80*);   // 0x0000000140533B80
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_140899E60>
{
public:
    typedef Record_140899E60 value_type;
    allocator() {}
    Record_140899E60* allocate(size_t n) { return static_cast<Record_140899E60*>(sub_000000014066C7B0()->Allocate(n * sizeof(Record_140899E60), alignof(Record_140899E60))); }
    void deallocate(Record_140899E60* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline void std::_Destroy_range<std::allocator<Record_140899E60>>(Record_140899E60* pFirst, Record_140899E60* const pLast, std::allocator<Record_140899E60>&) { sub_0000000140548430((Record_140548430*)(pFirst), (Record_140548430*)(pLast)); }
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<Record_140899E60>>::construct<Record_140899E60, Record_140899E60>(std::allocator<Record_140899E60>& tAllocator, Record_140899E60* const pWhere, Record_140899E60&& tValue) { sub_0000000140533B80((Object_140533B80*)(pWhere), (const Object_140533B80*)(&tValue)); }
template<> __forceinline Record_140899E60* std::vector<Record_140899E60>::_Umove(Record_140899E60* pFirst, Record_140899E60* pLast, Record_140899E60* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Record_140899E60>::_Umove_if_noexcept(Record_140899E60* pFirst, Record_140899E60* pLast, Record_140899E60* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Record_140899E60>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Record_140899E60>::_Change_array(Record_140899E60* const pNew, const size_t nSize, const size_t nCapacity)
{
    Record_140899E60*& pFirst = _Mypair._Myval2._Myfirst;
    Record_140899E60*& pLast = _Mypair._Myval2._Mylast;
    Record_140899E60*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Record_140899E60>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x0000000140899E60
template Record_140899E60* std::vector<Record_140899E60>::_Emplace_reallocate<Record_140899E60>(Record_140899E60* const pWhere, Record_140899E60&& tValue);
