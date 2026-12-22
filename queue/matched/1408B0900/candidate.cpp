// iblis: std:c++17
// EnTT: basic_registry::view<...>() const for two components, reached through the owner's registry pointer: the pools
// that exist make the view, and the smaller one drives the iteration. A missing pool gives an empty view.
#include <algorithm>
#include <memory>
#include <tuple>
#include <vector>

int sub_00000001405B9D50();   // 0x00000001405B9D50
int sub_00000001405BA6B0();   // 0x00000001405BA6B0

struct Packed_1408B0900
{
    int* pBegin;
    int* pEnd;
    int* pCapacity;
    unsigned long long size() const { return (unsigned long long)(pEnd - pBegin); }
};
// entt::basic_sparse_set
struct SparseSet_1408B0900
{
    void* pVtbl;                    // 0x00
    void* aSparse[3];               // 0x08
    Packed_1408B0900 packed;        // 0x20

    unsigned long long size() const { return packed.size(); }
};
struct PoolA_1408B0900 : SparseSet_1408B0900
{
    static unsigned int TypeIndex() { return sub_00000001405B9D50(); }
};
struct PoolB_1408B0900 : SparseSet_1408B0900
{
    static unsigned int TypeIndex() { return sub_00000001405BA6B0(); }
};

struct View_1408B0900
{
    const std::tuple<const PoolA_1408B0900*, const PoolB_1408B0900*> pools;   // 0x00
    const std::tuple<> filter;                                    // 0x10
    const SparseSet_1408B0900* const view;                              // 0x18

    const SparseSet_1408B0900* candidate() const
    {
        return (std::min)({ static_cast<const SparseSet_1408B0900*>(std::get<const PoolA_1408B0900*>(pools)),
                            static_cast<const SparseSet_1408B0900*>(std::get<const PoolB_1408B0900*>(pools)) },
                          [](const auto* lhs, const auto* rhs) { return lhs->size() < rhs->size(); });
    }

    View_1408B0900() noexcept : view{} {}
    View_1408B0900(const PoolA_1408B0900& a, const PoolB_1408B0900& b) noexcept : pools{ &a, &b }, filter{}, view{ candidate() } {}
};

struct PoolData_1408B0900
{
    void* aPoly[4];                 // 0x00
    SparseSet_1408B0900* pPool;     // 0x20
};

struct Registry_1408B0900
{
    PoolData_1408B0900* pBegin;     // 0x00
    PoolData_1408B0900* pEnd;       // 0x08
    PoolData_1408B0900* pCapacity;  // 0x10

    unsigned long long size() const { return pEnd - pBegin; }

    template <typename Pool>
    const Pool* assure() const
    {
        const auto index = Pool::TypeIndex();
        return (!(index < size()) || !pBegin[index].pPool) ? nullptr : static_cast<const Pool*>(pBegin[index].pPool);
    }

    View_1408B0900 View() const
    {
        return [](auto*... cpools) { return (cpools && ...) ? View_1408B0900{ *cpools... } : View_1408B0900{}; }(
            assure<PoolA_1408B0900>(), assure<PoolB_1408B0900>());
    }
};

struct Owner_1408B0900
{
    Registry_1408B0900* pRegistry;        // 0x00

    View_1408B0900 sub_00000001408B0900() const;
};

// 0x00000001408B0900
View_1408B0900 Owner_1408B0900::sub_00000001408B0900() const
{
    return pRegistry->View();
}
