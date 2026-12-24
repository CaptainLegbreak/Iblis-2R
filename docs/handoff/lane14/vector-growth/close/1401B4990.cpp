// Microsoft's std::vector<T>, with the game's allocator: grows the table of component pools of an EnTT registry to a new size.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
#include <utility>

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

struct Element_1401B1D20;
void sub_00000001401B1D20(Element_1401B1D20* pFirst, Element_1401B1D20* pLast);   // 0x00000001401B1D20

struct Callable_1401AE050;
typedef void (*Manager_1401AE050)(int nOp, Callable_1401AE050* pSource, Callable_1401AE050* pDest);

void sub_0000000140087430(int nOp, Callable_1401AE050* pSource, Callable_1401AE050* pDest);   // 0x0000000140087430
// iblis: differs a folded do-nothing function; here it is the empty callable's manager

// A type-erased callable: its manager moves (op 1) or destroys (op 2) the stored data.
struct Callable_1401AE050
{
    Manager_1401AE050 pfnManager;       // 0x00
    void* pData;                        // 0x08
    void* pExtra;                       // 0x10

    Callable_1401AE050() : pfnManager(&sub_0000000140087430), pData() {}
};
void sub_00000001401AE050(Callable_1401AE050* pFirst, Callable_1401AE050* pSecond);   // 0x00000001401AE050

// EnTT's poly storage: an any and the functions of what it holds.
struct Poly_1401B4990
{
    Callable_1401AE050 tStorage;        // 0x00
    const void* pVtable;                // 0x18

    Poly_1401B4990() : pVtable() {}
    Poly_1401B4990(Poly_1401B4990&& tOther) noexcept : Poly_1401B4990()
    {
        sub_00000001401AE050(&tStorage, &tOther.tStorage);
        std::swap(pVtable, tOther.pVtable);
    }
};
// EnTT's pool_data: a component's storage, owned, and its poly.
struct Pool_1401B4990
{
    Poly_1401B4990 tPoly;               // 0x00
    void* pPool = nullptr;              // 0x20

    Pool_1401B4990() = default;
    Pool_1401B4990(Pool_1401B4990&& tOther) noexcept : tPoly(std::move(tOther.tPoly)), pPool(std::exchange(tOther.pPool, nullptr)) {}
    ~Pool_1401B4990();
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Pool_1401B4990>
{
public:
    typedef Pool_1401B4990 value_type;
    allocator() {}
    Pool_1401B4990* allocate(size_t n) { return static_cast<Pool_1401B4990*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Pool_1401B4990), alignof(Pool_1401B4990))); }
    void deallocate(Pool_1401B4990* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline void std::_Destroy_range<std::allocator<Pool_1401B4990>>(Pool_1401B4990* pFirst, Pool_1401B4990* const pLast, std::allocator<Pool_1401B4990>&) { sub_00000001401B1D20((Element_1401B1D20*)pFirst, (Element_1401B1D20*)pLast); }
template<> [[noreturn]] void std::vector<Pool_1401B4990>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x00000001401B4990
template void std::vector<Pool_1401B4990>::_Resize_reallocate<std::_Value_init_tag>(const size_t nSize, const std::_Value_init_tag& tValue);
