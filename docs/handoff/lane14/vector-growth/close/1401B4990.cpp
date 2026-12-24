// Microsoft's std::vector<T>, with the game's allocator: grows the table of component pools of an EnTT registry to a new size.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
#include <utility>

// The game's allocator object: Allocate is its second function, Free its fifth.
struct IAllocator_1404CEF10
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_1404CEF10* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Element_1401743D0;
void sub_00000001401743D0(Element_1401743D0* pFirst, Element_1401743D0* pLast);   // 0x00000001401743D0

struct Callable_140170700;
typedef void (*Manager_140170700)(int nOp, Callable_140170700* pSource, Callable_140170700* pDest);

void sub_0000000140078600(int nOp, Callable_140170700* pSource, Callable_140170700* pDest);   // 0x0000000140078600
// iblis: differs a folded do-nothing function; here it is the empty callable's manager

// A type-erased callable: its manager moves (op 1) or destroys (op 2) the stored data.
struct Callable_140170700
{
    Manager_140170700 pfnManager;       // 0x00
    void* pData;                        // 0x08
    void* pExtra;                       // 0x10

    Callable_140170700() : pfnManager(&sub_0000000140078600), pData() {}
};
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond);   // 0x0000000140170700

// EnTT's poly storage: an any and the functions of what it holds.
struct Poly_140177040
{
    Callable_140170700 tStorage;        // 0x00
    const void* pVtable;                // 0x18

    Poly_140177040() : pVtable() {}
    Poly_140177040(Poly_140177040&& tOther) noexcept : Poly_140177040()
    {
        sub_0000000140170700(&tStorage, &tOther.tStorage);
        std::swap(pVtable, tOther.pVtable);
    }
};
// EnTT's pool_data: a component's storage, owned, and its poly.
struct Pool_140177040
{
    Poly_140177040 tPoly;               // 0x00
    void* pPool = nullptr;              // 0x20

    Pool_140177040() = default;
    Pool_140177040(Pool_140177040&& tOther) noexcept : tPoly(std::move(tOther.tPoly)), pPool(std::exchange(tOther.pPool, nullptr)) {}
    ~Pool_140177040();
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Pool_140177040>
{
public:
    typedef Pool_140177040 value_type;
    allocator() {}
    Pool_140177040* allocate(size_t n) { return static_cast<Pool_140177040*>(sub_000000014066C7B0()->Allocate(n * sizeof(Pool_140177040), alignof(Pool_140177040))); }
    void deallocate(Pool_140177040* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline void std::_Destroy_range<std::allocator<Pool_140177040>>(Pool_140177040* pFirst, Pool_140177040* const pLast, std::allocator<Pool_140177040>&) { sub_00000001401743D0((Element_1401743D0*)pFirst, (Element_1401743D0*)pLast); }
template<> [[noreturn]] void std::vector<Pool_140177040>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x0000000140177040
template void std::vector<Pool_140177040>::_Resize_reallocate<std::_Value_init_tag>(const size_t nSize, const std::_Value_init_tag& tValue);
