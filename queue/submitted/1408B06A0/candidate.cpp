// iblis: std:c++17
// EnTT: basic_registry::view<...>() const for two components, reached through the owner's registry pointer: the pools
// that exist make the view, and the smaller one drives the iteration. A missing pool gives an empty view.
#include <algorithm>
#include <memory>
#include <tuple>
#include <vector>

int sub_00000001405B9AB0();   // 0x00000001405B9AB0
int sub_00000001405BA6B0();   // 0x00000001405BA6B0

struct Packed_1408B06A0
{
    int* pBegin;
    int* pEnd;
    int* pCapacity;
    unsigned long long size() const { return (unsigned long long)(pEnd - pBegin); }
};
// entt::basic_sparse_set
struct SparseSet_1408B06A0
{
    void* pVtbl;                    // 0x00
    void* aSparse[3];               // 0x08
    Packed_1408B06A0 packed;        // 0x20

    unsigned long long size() const { return packed.size(); }
};
struct PoolA_1408B06A0 : SparseSet_1408B06A0
{
    static unsigned int TypeIndex() { return sub_00000001405B9AB0(); }
};
struct PoolB_1408B06A0 : SparseSet_1408B06A0
{
    static unsigned int TypeIndex() { return sub_00000001405BA6B0(); }
};

struct View_1408B06A0
{
    const std::tuple<const PoolA_1408B06A0*, const PoolB_1408B06A0*> pools;   // 0x00
    const std::tuple<> filter;                                    // 0x10
    const SparseSet_1408B06A0* const view;                              // 0x18

    const SparseSet_1408B06A0* candidate() const
    {
        return (std::min)({ static_cast<const SparseSet_1408B06A0*>(std::get<const PoolA_1408B06A0*>(pools)),
                            static_cast<const SparseSet_1408B06A0*>(std::get<const PoolB_1408B06A0*>(pools)) },
                          [](const auto* lhs, const auto* rhs) { return lhs->size() < rhs->size(); });
    }

    View_1408B06A0() noexcept : view{} {}
    View_1408B06A0(const PoolA_1408B06A0& a, const PoolB_1408B06A0& b) noexcept : pools{ &a, &b }, filter{}, view{ candidate() } {}
};

struct PoolData_1408B06A0
{
    void* aPoly[4];                 // 0x00
    SparseSet_1408B06A0* pPool;     // 0x20
};

struct Registry_1408B06A0
{
    PoolData_1408B06A0* pBegin;     // 0x00
    PoolData_1408B06A0* pEnd;       // 0x08
    PoolData_1408B06A0* pCapacity;  // 0x10

    unsigned long long size() const { return pEnd - pBegin; }

    template <typename Pool>
    const Pool* assure() const
    {
        const auto index = Pool::TypeIndex();
        return (!(index < size()) || !pBegin[index].pPool) ? nullptr : static_cast<const Pool*>(pBegin[index].pPool);
    }

    View_1408B06A0 View() const
    {
        return [](auto*... cpools) { return (cpools && ...) ? View_1408B06A0{ *cpools... } : View_1408B06A0{}; }(
            assure<PoolA_1408B06A0>(), assure<PoolB_1408B06A0>());
    }
};

struct Owner_1408B06A0
{
    Registry_1408B06A0* pRegistry;        // 0x00

    View_1408B06A0 sub_00000001408B06A0() const;
};

// 0x00000001408B06A0
View_1408B06A0 Owner_1408B06A0::sub_00000001408B06A0() const
{
    return pRegistry->View();
}
