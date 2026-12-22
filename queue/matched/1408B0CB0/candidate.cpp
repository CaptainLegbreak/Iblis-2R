// iblis: std:c++17
// EnTT: basic_registry::view<...>(exclude) const for two components and one excluded: the pools that exist make the view,
// and the smaller of the two drives the iteration. A missing pool gives an empty view.
#include <algorithm>
#include <memory>
#include <tuple>
#include <vector>

int sub_00000001401B4200();   // 0x00000001401B4200
int sub_00000001405BA0B0();   // 0x00000001405BA0B0
unsigned long long sub_00000001405BA770();   // 0x00000001405BA770
// iblis: differs this unit's own view of the types; same registers and sizes

struct Packed_1408B0CB0
{
    int* pBegin;
    int* pEnd;
    int* pCapacity;
    unsigned long long size() const { return (unsigned long long)(pEnd - pBegin); }
};
// entt::basic_sparse_set
struct SparseSet_1408B0CB0
{
    void* pVtbl;                    // 0x00
    void* aSparse[3];               // 0x08
    Packed_1408B0CB0 packed;        // 0x20

    unsigned long long size() const { return packed.size(); }
};
struct PoolA_1408B0CB0 : SparseSet_1408B0CB0
{
    static unsigned int TypeIndex() { return sub_00000001405BA0B0(); }
};
struct PoolB_1408B0CB0 : SparseSet_1408B0CB0
{
    static unsigned int TypeIndex() { return sub_00000001401B4200(); }
};
struct PoolX_1408B0CB0 : SparseSet_1408B0CB0
{
    static unsigned int TypeIndex() { return sub_00000001405BA770(); }
};

struct View_1408B0CB0
{
    const std::tuple<const PoolA_1408B0CB0*, const PoolB_1408B0CB0*> pools;   // 0x00
    const std::tuple<const PoolX_1408B0CB0*> filter;                                  // 0x10
    const SparseSet_1408B0CB0* const view;                                            // 0x18

    const SparseSet_1408B0CB0* candidate() const
    {
        return (std::min)({ static_cast<const SparseSet_1408B0CB0*>(std::get<const PoolA_1408B0CB0*>(pools)),
                            static_cast<const SparseSet_1408B0CB0*>(std::get<const PoolB_1408B0CB0*>(pools)) },
                          [](const auto* lhs, const auto* rhs) { return lhs->size() < rhs->size(); });
    }

    View_1408B0CB0() noexcept : view{} {}
    View_1408B0CB0(const PoolA_1408B0CB0& a, const PoolB_1408B0CB0& b, const PoolX_1408B0CB0& x) noexcept
        : pools{ &a, &b }, filter{ &x }, view{ candidate() }
    {
    }
};

struct PoolData_1408B0CB0
{
    void* aPoly[4];                 // 0x00
    SparseSet_1408B0CB0* pPool;     // 0x20
};

struct Registry_1408B0CB0
{
    PoolData_1408B0CB0* pBegin;     // 0x00
    PoolData_1408B0CB0* pEnd;       // 0x08
    PoolData_1408B0CB0* pCapacity;  // 0x10

    unsigned long long size() const { return pEnd - pBegin; }

    template <typename Pool>
    const Pool* assure() const
    {
        const auto index = Pool::TypeIndex();
        return ((index >= size()) || !pBegin[index].pPool) ? nullptr : static_cast<const Pool*>(pBegin[index].pPool);
    }

    View_1408B0CB0 sub_00000001408B0CB0() const;
};

// 0x00000001408B0CB0
View_1408B0CB0 Registry_1408B0CB0::sub_00000001408B0CB0() const
{
    return [](auto*... cpools) { return (cpools && ...) ? View_1408B0CB0{ *cpools... } : View_1408B0CB0{}; }(
        assure<PoolA_1408B0CB0>(), assure<PoolB_1408B0CB0>(), assure<PoolX_1408B0CB0>());
}
