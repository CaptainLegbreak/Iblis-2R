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

struct Array_14084E250;
struct Array_140534510;
void sub_0000000140534D10(Array_140534510* pThis, Array_140534510* pOther);   // 0x0000000140534D10
struct Array_14084E250
{
    void* pFirst = nullptr;
    void* pLast = nullptr;
    void* pEnd = nullptr;

    Array_14084E250(const Array_14084E250& tOther) { sub_0000000140534D10((Array_140534510*)this, (Array_140534510*)&tOther); }
    Array_14084E250(Array_14084E250&& tOther);
    ~Array_14084E250();
};
struct Pair_14084E250
{
    Array_14084E250 tFirst;                 // 0x00
    Array_14084E250 tSecond;                // 0x18
};

struct Record_140850550;
Record_140850550* sub_0000000140850550(void*, Record_140850550*, Record_140850550*, Record_140850550*);   // 0x0000000140850550
struct Element_0000000140846AF0;
void sub_0000000140846AF0(void*, const Element_0000000140846AF0*, const Element_0000000140846AF0*, Element_0000000140846AF0*);   // 0x0000000140846AF0
struct Pair_140533C80;
struct Vector_140846A50;
void sub_0000000140846A50(Vector_140846A50*, Pair_140533C80*, unsigned long long, unsigned long long);   // 0x0000000140846A50
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Pair_14084E250>
{
public:
    typedef Pair_14084E250 value_type;
    allocator() {}
    Pair_14084E250* allocate(size_t n) { return static_cast<Pair_14084E250*>(sub_000000014066C7B0()->Allocate(n * sizeof(Pair_14084E250), alignof(Pair_14084E250))); }
    void deallocate(Pair_14084E250* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Pair_14084E250* std::vector<Pair_14084E250>::_Umove(Pair_14084E250* pFirst, Pair_14084E250* pLast, Pair_14084E250* pTo) { return (Pair_14084E250*)sub_0000000140850550((void*)(this), (Record_140850550*)(pFirst), (Record_140850550*)(pLast), (Record_140850550*)(pTo)); }
template<> __forceinline void std::vector<Pair_14084E250>::_Umove_if_noexcept(Pair_14084E250* pFirst, Pair_14084E250* pLast, Pair_14084E250* pTo) { sub_0000000140846AF0(nullptr, (const Element_0000000140846AF0*)(pFirst), (const Element_0000000140846AF0*)(pLast), (Element_0000000140846AF0*)(pTo)); }
template<> __forceinline void std::vector<Pair_14084E250>::_Change_array(Pair_14084E250* const pNew, const size_t nSize, const size_t nCapacity) { sub_0000000140846A50((Vector_140846A50*)(this), (Pair_140533C80*)(pNew), (unsigned long long)(nSize), (unsigned long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<Pair_14084E250>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x000000014084E250
template Pair_14084E250* std::vector<Pair_14084E250>::_Emplace_reallocate<const Pair_14084E250&>(Pair_14084E250* const pWhere, const Pair_14084E250& tValue);
