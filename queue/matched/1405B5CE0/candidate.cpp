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

struct StringView_140237810;
struct String_140237810;
String_140237810* sub_0000000140237810(String_140237810* pString, const StringView_140237810* pSource);   // 0x0000000140237810
// A string that owns its storage unless the capacity is negative.
struct Inner_14051EDB0
{
    char* pData;                 // 0x00
    unsigned long long nSize;    // 0x08
    long long nCapacity;         // 0x10
    char aBuffer[0x40];          // 0x18

    Inner_14051EDB0(Inner_14051EDB0&& tOther);   // 0x000000014051EDB0
    Inner_14051EDB0(const Inner_14051EDB0& tOther) { sub_0000000140237810(reinterpret_cast<String_140237810*>(this), reinterpret_cast<const StringView_140237810*>(&tOther)); }
};
struct Optional
{
    bool bValue;
    bool bSet;

    Optional(const Optional& t) 
    {
        bSet = t.bSet;
        if (bSet)
            bValue = t.bValue;
    }
};
struct Object_140561100;
void sub_0000000140561100(Object_140561100*);   // 0x0000000140561100
struct Record_1405BB400
{
    Inner_14051EDB0 tFirst;    // 0x00
    Inner_14051EDB0 tSecond;   // 0x58
    bool bFlag;                // 0xB0
    Optional tValue;           // 0xB1

    Record_1405BB400(const Record_1405BB400&) = default;
    Record_1405BB400(Record_1405BB400&&) = default;
    ~Record_1405BB400() { sub_0000000140561100(reinterpret_cast<Object_140561100*>(this)); }
};

struct Record_1405BB400;
Record_1405BB400* sub_00000001405BB400(void*, Record_1405BB400*, Record_1405BB400*, Record_1405BB400*);   // 0x00000001405BB400
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_1405BB400>
{
public:
    typedef Record_1405BB400 value_type;
    allocator() {}
    Record_1405BB400* allocate(size_t n) { return static_cast<Record_1405BB400*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Record_1405BB400), alignof(Record_1405BB400))); }
    void deallocate(Record_1405BB400* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Record_1405BB400* std::vector<Record_1405BB400>::_Umove(Record_1405BB400* pFirst, Record_1405BB400* pLast, Record_1405BB400* pTo) { return (Record_1405BB400*)sub_00000001405BB400(nullptr, (Record_1405BB400*)(pFirst), (Record_1405BB400*)(pLast), (Record_1405BB400*)(pTo)); }
template<> __forceinline void std::vector<Record_1405BB400>::_Umove_if_noexcept(Record_1405BB400* pFirst, Record_1405BB400* pLast, Record_1405BB400* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Record_1405BB400>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Record_1405BB400>::_Change_array(Record_1405BB400* const pNew, const size_t nSize, const size_t nCapacity)
{
    Record_1405BB400*& pFirst = _Mypair._Myval2._Myfirst;
    Record_1405BB400*& pLast = _Mypair._Myval2._Mylast;
    Record_1405BB400*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Record_1405BB400>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x00000001405B5CE0
template Record_1405BB400* std::vector<Record_1405BB400>::_Emplace_reallocate<Record_1405BB400>(Record_1405BB400* const pWhere, Record_1405BB400&& tValue);
