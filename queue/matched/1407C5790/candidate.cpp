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

struct Owner_1407C5790;
struct Head_1407C5790
{
    void* p08 = nullptr;               // 0x00
    int n10 = 0;                       // 0x08
    unsigned char n14 = 0;             // 0x0C
    unsigned char n15 = 1;             // 0x0D
    short n16 = -1;                    // 0x0E
};
struct Flags_1407C5790
{
    int n1C = 0x13;                    // 0x00
    int n20 = 3;                       // 0x04
    unsigned short nCleared : 7;       // 0x08
    unsigned short nLeft : 9;          //       not written here

    Flags_1407C5790() { nCleared = 0; }
};
// A record made from the object it belongs to; what the fields mean isn't known.
struct Record_1407C5790
{
    Owner_1407C5790* pOwner;           // 0x00
    Head_1407C5790 tHead;              // 0x08
    bool b18 = false;                  // 0x18
    Flags_1407C5790 tFlags;            // 0x1C
    void* p28 = nullptr;               // 0x28
    void* p30 = nullptr;               // 0x30
    void* p38 = nullptr;               // 0x38
    void* p40 = nullptr;               // 0x40
    void* p48 = nullptr;               // 0x48
    void* p50 = nullptr;               // 0x50
    void* p58 = nullptr;               // 0x58
    void* p60 = nullptr;               // 0x60
    void* p68 = nullptr;               // 0x68
    void* p70 = nullptr;               // 0x70
    void* p78 = nullptr;               // 0x78
    int n80 = 0;                       // 0x80

    Record_1407C5790(Owner_1407C5790* pSource) { pOwner = pSource; }
};

struct Record_1407C8930;
struct Record_1407C8930
{
    unsigned long long a[17];               // 0x00
};
// 0x00000001407C8930
static __declspec(noinline) Record_1407C8930* sub_00000001407C8930(const Record_1407C8930* pFirst, const Record_1407C8930* pLast, Record_1407C8930* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
    return pDest;
}
struct Element_1407C7FE0;
struct Vector_1407C7FE0
{
    void ChangeArray(Element_1407C7FE0*, unsigned long long, unsigned long long);   // 0x00000001407C7FE0
};
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_1407C5790>
{
public:
    typedef Record_1407C5790 value_type;
    allocator() {}
    Record_1407C5790* allocate(size_t n) { return static_cast<Record_1407C5790*>(sub_000000014066C7B0()->Allocate(n * sizeof(Record_1407C5790), alignof(Record_1407C5790))); }
    void deallocate(Record_1407C5790* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Record_1407C5790* std::vector<Record_1407C5790>::_Umove(Record_1407C5790* pFirst, Record_1407C5790* pLast, Record_1407C5790* pTo) { return (Record_1407C5790*)sub_00000001407C8930((const Record_1407C8930*)(pFirst), (const Record_1407C8930*)(pLast), (Record_1407C8930*)(pTo)); }
template<> __forceinline void std::vector<Record_1407C5790>::_Umove_if_noexcept(Record_1407C5790* pFirst, Record_1407C5790* pLast, Record_1407C5790* pTo) { _Umove(pFirst, pLast, pTo); }
template<> __forceinline void std::vector<Record_1407C5790>::_Change_array(Record_1407C5790* const pNew, const size_t nSize, const size_t nCapacity) { ((Vector_1407C7FE0*)this)->ChangeArray((Element_1407C7FE0*)pNew, nSize, nCapacity); }
template<> [[noreturn]] void std::vector<Record_1407C5790>::_Xlength();   // 0x0000000140177220
Record_1407C8930* sub_00000001407C8930(const Record_1407C8930*, const Record_1407C8930*, Record_1407C8930*);   // 0x00000001407C8930

// 0x00000001407C5790
template Record_1407C5790* std::vector<Record_1407C5790>::_Emplace_reallocate<Owner_1407C5790*&>(Record_1407C5790* const pWhere, Owner_1407C5790*& pSource);
