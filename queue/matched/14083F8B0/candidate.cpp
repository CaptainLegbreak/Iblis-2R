// iblis: std:c++17
// EnTT: basic_registry::view<...>(exclude) const for two components and one excluded: the pools that exist make the view,
// and the smaller of the two drives the iteration. A missing pool gives an empty view.
#include <algorithm>
#include <memory>
#include <tuple>
#include <vector>

int sub_00000001401768B0();   // 0x00000001401768B0
int sub_000000014054B5E0();   // 0x000000014054B5E0
unsigned long long sub_000000014054BCA0();   // 0x000000014054BCA0
// iblis: differs this unit's own view of the types; same registers and sizes

struct Packed_14083F8B0
{
    int* pBegin;
    int* pEnd;
    int* pCapacity;
    unsigned long long size() const { return (unsigned long long)(pEnd - pBegin); }
};
// entt::basic_sparse_set
struct SparseSet_14083F8B0
{
    void* pVtbl;                    // 0x00
    void* aSparse[3];               // 0x08
    Packed_14083F8B0 packed;        // 0x20

    unsigned long long size() const { return packed.size(); }
};
struct PoolA_14083F8B0 : SparseSet_14083F8B0
{
    static unsigned int TypeIndex() { return sub_000000014054B5E0(); }
};
struct PoolB_14083F8B0 : SparseSet_14083F8B0
{
    static unsigned int TypeIndex() { return sub_00000001401768B0(); }
};
struct PoolX_14083F8B0 : SparseSet_14083F8B0
{
    static unsigned int TypeIndex() { return sub_000000014054BCA0(); }
};

struct View_14083F8B0
{
    const std::tuple<const PoolA_14083F8B0*, const PoolB_14083F8B0*> pools;   // 0x00
    const std::tuple<const PoolX_14083F8B0*> filter;                                  // 0x10
    const SparseSet_14083F8B0* const view;                                            // 0x18

    const SparseSet_14083F8B0* candidate() const
    {
        return (std::min)({ static_cast<const SparseSet_14083F8B0*>(std::get<const PoolA_14083F8B0*>(pools)),
                            static_cast<const SparseSet_14083F8B0*>(std::get<const PoolB_14083F8B0*>(pools)) },
                          [](const auto* lhs, const auto* rhs) { return lhs->size() < rhs->size(); });
    }

    View_14083F8B0() noexcept : view{} {}
    View_14083F8B0(const PoolA_14083F8B0& a, const PoolB_14083F8B0& b, const PoolX_14083F8B0& x) noexcept
        : pools{ &a, &b }, filter{ &x }, view{ candidate() }
    {
    }
};

struct PoolData_14083F8B0
{
    void* aPoly[4];                 // 0x00
    SparseSet_14083F8B0* pPool;     // 0x20
};

struct Registry_14083F8B0
{
    PoolData_14083F8B0* pBegin;     // 0x00
    PoolData_14083F8B0* pEnd;       // 0x08
    PoolData_14083F8B0* pCapacity;  // 0x10

    unsigned long long size() const { return pEnd - pBegin; }

    template <typename Pool>
    const Pool* assure() const
    {
        const auto index = Pool::TypeIndex();
        return ((index >= size()) || !pBegin[index].pPool) ? nullptr : static_cast<const Pool*>(pBegin[index].pPool);
    }

    View_14083F8B0 sub_000000014083F8B0() const;
};

// 0x000000014083F8B0
View_14083F8B0 Registry_14083F8B0::sub_000000014083F8B0() const
{
    return [](auto*... cpools) { return (cpools && ...) ? View_14083F8B0{ *cpools... } : View_14083F8B0{}; }(
        assure<PoolA_14083F8B0>(), assure<PoolB_14083F8B0>(), assure<PoolX_14083F8B0>());
}
