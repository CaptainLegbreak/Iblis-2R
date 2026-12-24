// iblis: std:c++17
// EnTT: basic_registry::view<...>() const for two components, reached through the owner's registry pointer: the pools
// that exist make the view, and the smaller one drives the iteration. A missing pool gives an empty view.
#include <algorithm>
#include <memory>
#include <tuple>
#include <vector>

int sub_000000014054AC80();   // 0x000000014054AC80
int sub_000000014054BBE0();   // 0x000000014054BBE0

struct Packed_14083F3D0
{
    int* pBegin;
    int* pEnd;
    int* pCapacity;
    unsigned long long size() const { return (unsigned long long)(pEnd - pBegin); }
};
// entt::basic_sparse_set
struct SparseSet_14083F3D0
{
    void* pVtbl;                    // 0x00
    void* aSparse[3];               // 0x08
    Packed_14083F3D0 packed;        // 0x20

    unsigned long long size() const { return packed.size(); }
};
struct PoolA_14083F3D0 : SparseSet_14083F3D0
{
    static unsigned int TypeIndex() { return sub_000000014054AC80(); }
};
struct PoolB_14083F3D0 : SparseSet_14083F3D0
{
    static unsigned int TypeIndex() { return sub_000000014054BBE0(); }
};

struct View_14083F3D0
{
    const std::tuple<const PoolA_14083F3D0*, const PoolB_14083F3D0*> pools;   // 0x00
    const std::tuple<> filter;                                    // 0x10
    const SparseSet_14083F3D0* const view;                              // 0x18

    const SparseSet_14083F3D0* candidate() const
    {
        return (std::min)({ static_cast<const SparseSet_14083F3D0*>(std::get<const PoolA_14083F3D0*>(pools)),
                            static_cast<const SparseSet_14083F3D0*>(std::get<const PoolB_14083F3D0*>(pools)) },
                          [](const auto* lhs, const auto* rhs) { return lhs->size() < rhs->size(); });
    }

    View_14083F3D0() noexcept : view{} {}
    View_14083F3D0(const PoolA_14083F3D0& a, const PoolB_14083F3D0& b) noexcept : pools{ &a, &b }, filter{}, view{ candidate() } {}
};

struct PoolData_14083F3D0
{
    void* aPoly[4];                 // 0x00
    SparseSet_14083F3D0* pPool;     // 0x20
};

struct Registry_14083F3D0
{
    PoolData_14083F3D0* pBegin;     // 0x00
    PoolData_14083F3D0* pEnd;       // 0x08
    PoolData_14083F3D0* pCapacity;  // 0x10

    unsigned long long size() const { return pEnd - pBegin; }

    template <typename Pool>
    const Pool* assure() const
    {
        const auto index = Pool::TypeIndex();
        return (!(index < size()) || !pBegin[index].pPool) ? nullptr : static_cast<const Pool*>(pBegin[index].pPool);
    }

    View_14083F3D0 View() const
    {
        return [](auto*... cpools) { return (cpools && ...) ? View_14083F3D0{ *cpools... } : View_14083F3D0{}; }(
            assure<PoolA_14083F3D0>(), assure<PoolB_14083F3D0>());
    }
};

struct Owner_14083F3D0
{
    Registry_14083F3D0* pRegistry;        // 0x00

    View_14083F3D0 sub_000000014083F3D0() const;
};

// 0x000000014083F3D0
View_14083F3D0 Owner_14083F3D0::sub_000000014083F3D0() const
{
    return pRegistry->View();
}
