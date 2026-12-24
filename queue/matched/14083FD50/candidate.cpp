// iblis: std:c++17
// EnTT: basic_registry::view<...>() const for three components: the pools that exist make the view, and the smallest one
// drives the iteration. A missing pool gives an empty view.
#include <algorithm>
#include <memory>
#include <tuple>
#include <vector>

int sub_000000014052D580();   // 0x000000014052D580
int sub_00000001401768B0();   // 0x00000001401768B0
int sub_000000014054BCA0();   // 0x000000014054BCA0

struct Packed_14083FD50
{
    int* pBegin;
    int* pEnd;
    int* pCapacity;
    unsigned long long size() const { return (unsigned long long)(pEnd - pBegin); }
};
// entt::basic_sparse_set
struct SparseSet_14083FD50
{
    void* pVtbl;                    // 0x00
    void* aSparse[3];               // 0x08
    Packed_14083FD50 packed;        // 0x20

    unsigned long long size() const { return packed.size(); }
};
struct PoolA_14083FD50 : SparseSet_14083FD50
{
    static unsigned int TypeIndex() { return sub_000000014052D580(); }
};
struct PoolB_14083FD50 : SparseSet_14083FD50
{
    static unsigned int TypeIndex() { return sub_00000001401768B0(); }
};
struct PoolC_14083FD50 : SparseSet_14083FD50
{
    static unsigned int TypeIndex() { return sub_000000014054BCA0(); }
};

struct View_14083FD50
{
    const std::tuple<const PoolA_14083FD50*, const PoolB_14083FD50*, const PoolC_14083FD50*> pools;   // 0x00
    const std::tuple<> filter;                                                                         // 0x18
    const SparseSet_14083FD50* const view;                                                             // 0x20

    const SparseSet_14083FD50* candidate() const
    {
        return (std::min)({ static_cast<const SparseSet_14083FD50*>(std::get<const PoolA_14083FD50*>(pools)),
                            static_cast<const SparseSet_14083FD50*>(std::get<const PoolB_14083FD50*>(pools)),
                            static_cast<const SparseSet_14083FD50*>(std::get<const PoolC_14083FD50*>(pools)) },
                          [](const auto* lhs, const auto* rhs) { return lhs->size() < rhs->size(); });
    }

    View_14083FD50() noexcept : view{} {}
    View_14083FD50(const PoolA_14083FD50& a, const PoolB_14083FD50& b, const PoolC_14083FD50& c) noexcept
        : pools{ &a, &b, &c }, filter{}, view{ candidate() }
    {
    }
};

struct PoolData_14083FD50
{
    void* aPoly[4];                 // 0x00
    SparseSet_14083FD50* pPool;     // 0x20
};

struct Registry_14083FD50
{
    PoolData_14083FD50* pBegin;     // 0x00
    PoolData_14083FD50* pEnd;       // 0x08
    PoolData_14083FD50* pCapacity;  // 0x10

    unsigned long long size() const { return pEnd - pBegin; }

    template <typename Pool>
    const Pool* assure() const
    {
        const auto index = Pool::TypeIndex();
        return (!(index < size()) || !pBegin[index].pPool) ? nullptr : static_cast<const Pool*>(pBegin[index].pPool);
    }

    View_14083FD50 View() const;
};

// 0x000000014083FD50
View_14083FD50 Registry_14083FD50::View() const
{
    return [](auto*... cpools) { return (cpools && ...) ? View_14083FD50{ *cpools... } : View_14083FD50{}; }(
        assure<PoolA_14083FD50>(), assure<PoolB_14083FD50>(), assure<PoolC_14083FD50>());
}
