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

struct Owner_140836950;
struct Head_140836950
{
    void* p08 = nullptr;               // 0x00
    int n10 = 0;                       // 0x08
    unsigned char n14 = 0;             // 0x0C
    unsigned char n15 = 1;             // 0x0D
    short n16 = -1;                    // 0x0E
};
struct Flags_140836950
{
    int n1C = 0x13;                    // 0x00
    int n20 = 3;                       // 0x04
    unsigned short nCleared : 7;       // 0x08
    unsigned short nLeft : 9;          //       not written here

    Flags_140836950() { nCleared = 0; }
};
// A record made from the object it belongs to; what the fields mean isn't known.
struct Record_140836950
{
    Owner_140836950* pOwner;           // 0x00
    Head_140836950 tHead;              // 0x08
    bool b18 = false;                  // 0x18
    Flags_140836950 tFlags;            // 0x1C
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

    Record_140836950(Owner_140836950* pSource) { pOwner = pSource; }
};

struct Record_140839AF0;
struct Record_140839AF0
{
    unsigned long long a[17];               // 0x00
};
// 0x0000000140839AF0
static __declspec(noinline) Record_140839AF0* sub_0000000140839AF0(const Record_140839AF0* pFirst, const Record_140839AF0* pLast, Record_140839AF0* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
    return pDest;
}
struct Element_1408391A0;
struct Vector_1408391A0
{
    void ChangeArray(Element_1408391A0*, unsigned long long, unsigned long long);   // 0x00000001408391A0
};
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_140836950>
{
public:
    typedef Record_140836950 value_type;
    allocator() {}
    Record_140836950* allocate(size_t n) { return static_cast<Record_140836950*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Record_140836950), alignof(Record_140836950))); }
    void deallocate(Record_140836950* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Record_140836950* std::vector<Record_140836950>::_Umove(Record_140836950* pFirst, Record_140836950* pLast, Record_140836950* pTo) { return (Record_140836950*)sub_0000000140839AF0((const Record_140839AF0*)(pFirst), (const Record_140839AF0*)(pLast), (Record_140839AF0*)(pTo)); }
template<> __forceinline void std::vector<Record_140836950>::_Umove_if_noexcept(Record_140836950* pFirst, Record_140836950* pLast, Record_140836950* pTo) { _Umove(pFirst, pLast, pTo); }
template<> __forceinline void std::vector<Record_140836950>::_Change_array(Record_140836950* const pNew, const size_t nSize, const size_t nCapacity) { ((Vector_1408391A0*)this)->ChangeArray((Element_1408391A0*)pNew, nSize, nCapacity); }
template<> [[noreturn]] void std::vector<Record_140836950>::_Xlength();   // 0x00000001401B4B70
Record_140839AF0* sub_0000000140839AF0(const Record_140839AF0*, const Record_140839AF0*, Record_140839AF0*);   // 0x0000000140839AF0

// 0x0000000140836950
template Record_140836950* std::vector<Record_140836950>::_Emplace_reallocate<Owner_140836950*&>(Record_140836950* const pWhere, Owner_140836950*& pSource);
