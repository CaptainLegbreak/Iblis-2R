// iblis: std:c++17
// EnTT: basic_registry::view<...>() const for two components, reached through the owner's registry pointer: the pools
// that exist make the view, and the smaller one drives the iteration. A missing pool gives an empty view.
#include <algorithm>
#include <memory>
#include <tuple>
#include <vector>

int sub_00000001405B9B10();   // 0x00000001405B9B10
int sub_00000001405BA6B0();   // 0x00000001405BA6B0

struct Packed_1408B0570
{
    int* pBegin;
    int* pEnd;
    int* pCapacity;
    unsigned long long size() const { return (unsigned long long)(pEnd - pBegin); }
};
// entt::basic_sparse_set
struct SparseSet_1408B0570
{
    void* pVtbl;                    // 0x00
    void* aSparse[3];               // 0x08
    Packed_1408B0570 packed;        // 0x20

    unsigned long long size() const { return packed.size(); }
};
struct PoolA_1408B0570 : SparseSet_1408B0570
{
    static unsigned int TypeIndex() { return sub_00000001405B9B10(); }
};
struct PoolB_1408B0570 : SparseSet_1408B0570
{
    static unsigned int TypeIndex() { return sub_00000001405BA6B0(); }
};

struct View_1408B0570
{
    const std::tuple<const PoolA_1408B0570*, const PoolB_1408B0570*> pools;   // 0x00
    const std::tuple<> filter;                                    // 0x10
    const SparseSet_1408B0570* const view;                              // 0x18

    const SparseSet_1408B0570* candidate() const
    {
        return (std::min)({ static_cast<const SparseSet_1408B0570*>(std::get<const PoolA_1408B0570*>(pools)),
                            static_cast<const SparseSet_1408B0570*>(std::get<const PoolB_1408B0570*>(pools)) },
                          [](const auto* lhs, const auto* rhs) { return lhs->size() < rhs->size(); });
    }

    View_1408B0570() noexcept : view{} {}
    View_1408B0570(const PoolA_1408B0570& a, const PoolB_1408B0570& b) noexcept : pools{ &a, &b }, filter{}, view{ candidate() } {}
};

struct PoolData_1408B0570
{
    void* aPoly[4];                 // 0x00
    SparseSet_1408B0570* pPool;     // 0x20
};

struct Registry_1408B0570
{
    PoolData_1408B0570* pBegin;     // 0x00
    PoolData_1408B0570* pEnd;       // 0x08
    PoolData_1408B0570* pCapacity;  // 0x10

    unsigned long long size() const { return pEnd - pBegin; }

    template <typename Pool>
    const Pool* assure() const
    {
        const auto index = Pool::TypeIndex();
        return (!(index < size()) || !pBegin[index].pPool) ? nullptr : static_cast<const Pool*>(pBegin[index].pPool);
    }

    View_1408B0570 View() const
    {
        return [](auto*... cpools) { return (cpools && ...) ? View_1408B0570{ *cpools... } : View_1408B0570{}; }(
            assure<PoolA_1408B0570>(), assure<PoolB_1408B0570>());
    }
};

struct Owner_1408B0570
{
    Registry_1408B0570* pRegistry;        // 0x00

    View_1408B0570 sub_00000001408B0570() const;
};

// 0x00000001408B0570
View_1408B0570 Owner_1408B0570::sub_00000001408B0570() const
{
    return pRegistry->View();
}
