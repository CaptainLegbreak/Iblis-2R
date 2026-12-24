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

struct StringView_1401F2B60;
struct String_1401F2B60;
String_1401F2B60* sub_00000001401F2B60(String_1401F2B60* pString, const StringView_1401F2B60* pSource);   // 0x00000001401F2B60
// A string that owns its storage unless the capacity is negative.
struct Inner_1404B0A80
{
    char* pData;                 // 0x00
    unsigned long long nSize;    // 0x08
    long long nCapacity;         // 0x10
    char aBuffer[0x40];          // 0x18

    Inner_1404B0A80(Inner_1404B0A80&& tOther);   // 0x00000001404B0A80
    Inner_1404B0A80(const Inner_1404B0A80& tOther) { sub_00000001401F2B60(reinterpret_cast<String_1401F2B60*>(this), reinterpret_cast<const StringView_1401F2B60*>(&tOther)); }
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
struct Object_1404F2680;
void sub_00000001404F2680(Object_1404F2680*);   // 0x00000001404F2680
struct Record_14054C930
{
    Inner_1404B0A80 tFirst;    // 0x00
    Inner_1404B0A80 tSecond;   // 0x58
    bool bFlag;                // 0xB0
    Optional tValue;           // 0xB1

    Record_14054C930(const Record_14054C930&) = default;
    Record_14054C930(Record_14054C930&&) = default;
    ~Record_14054C930() { sub_00000001404F2680(reinterpret_cast<Object_1404F2680*>(this)); }
};

struct Record_14054C930;
Record_14054C930* sub_000000014054C930(void*, Record_14054C930*, Record_14054C930*, Record_14054C930*);   // 0x000000014054C930
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_14054C930>
{
public:
    typedef Record_14054C930 value_type;
    allocator() {}
    Record_14054C930* allocate(size_t n) { return static_cast<Record_14054C930*>(sub_000000014066C7B0()->Allocate(n * sizeof(Record_14054C930), alignof(Record_14054C930))); }
    void deallocate(Record_14054C930* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Record_14054C930* std::vector<Record_14054C930>::_Umove(Record_14054C930* pFirst, Record_14054C930* pLast, Record_14054C930* pTo) { return (Record_14054C930*)sub_000000014054C930(nullptr, (Record_14054C930*)(pFirst), (Record_14054C930*)(pLast), (Record_14054C930*)(pTo)); }
template<> __forceinline void std::vector<Record_14054C930>::_Umove_if_noexcept(Record_14054C930* pFirst, Record_14054C930* pLast, Record_14054C930* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Record_14054C930>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Record_14054C930>::_Change_array(Record_14054C930* const pNew, const size_t nSize, const size_t nCapacity)
{
    Record_14054C930*& pFirst = _Mypair._Myval2._Myfirst;
    Record_14054C930*& pLast = _Mypair._Myval2._Mylast;
    Record_14054C930*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Record_14054C930>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x0000000140547210
template Record_14054C930* std::vector<Record_14054C930>::_Emplace_reallocate<Record_14054C930>(Record_14054C930* const pWhere, Record_14054C930&& tValue);
