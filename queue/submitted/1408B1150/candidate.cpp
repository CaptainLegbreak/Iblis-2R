// iblis: std:c++17
// EnTT: basic_registry::view<...>() const for three components: the pools that exist make the view, and the smallest one
// drives the iteration. A missing pool gives an empty view.
#include <algorithm>
#include <memory>
#include <tuple>
#include <vector>

int sub_000000014059BEB0();   // 0x000000014059BEB0
int sub_00000001401B4200();   // 0x00000001401B4200
int sub_00000001405BA770();   // 0x00000001405BA770

struct Packed_1408B1150
{
    int* pBegin;
    int* pEnd;
    int* pCapacity;
    unsigned long long size() const { return (unsigned long long)(pEnd - pBegin); }
};
// entt::basic_sparse_set
struct SparseSet_1408B1150
{
    void* pVtbl;                    // 0x00
    void* aSparse[3];               // 0x08
    Packed_1408B1150 packed;        // 0x20

    unsigned long long size() const { return packed.size(); }
};
struct PoolA_1408B1150 : SparseSet_1408B1150
{
    static unsigned int TypeIndex() { return sub_000000014059BEB0(); }
};
struct PoolB_1408B1150 : SparseSet_1408B1150
{
    static unsigned int TypeIndex() { return sub_00000001401B4200(); }
};
struct PoolC_1408B1150 : SparseSet_1408B1150
{
    static unsigned int TypeIndex() { return sub_00000001405BA770(); }
};

struct View_1408B1150
{
    const std::tuple<const PoolA_1408B1150*, const PoolB_1408B1150*, const PoolC_1408B1150*> pools;   // 0x00
    const std::tuple<> filter;                                                                         // 0x18
    const SparseSet_1408B1150* const view;                                                             // 0x20

    const SparseSet_1408B1150* candidate() const
    {
        return (std::min)({ static_cast<const SparseSet_1408B1150*>(std::get<const PoolA_1408B1150*>(pools)),
                            static_cast<const SparseSet_1408B1150*>(std::get<const PoolB_1408B1150*>(pools)),
                            static_cast<const SparseSet_1408B1150*>(std::get<const PoolC_1408B1150*>(pools)) },
                          [](const auto* lhs, const auto* rhs) { return lhs->size() < rhs->size(); });
    }

    View_1408B1150() noexcept : view{} {}
    View_1408B1150(const PoolA_1408B1150& a, const PoolB_1408B1150& b, const PoolC_1408B1150& c) noexcept
        : pools{ &a, &b, &c }, filter{}, view{ candidate() }
    {
    }
};

struct PoolData_1408B1150
{
    void* aPoly[4];                 // 0x00
    SparseSet_1408B1150* pPool;     // 0x20
};

struct Registry_1408B1150
{
    PoolData_1408B1150* pBegin;     // 0x00
    PoolData_1408B1150* pEnd;       // 0x08
    PoolData_1408B1150* pCapacity;  // 0x10

    unsigned long long size() const { return pEnd - pBegin; }

    template <typename Pool>
    const Pool* assure() const
    {
        const auto index = Pool::TypeIndex();
        return (!(index < size()) || !pBegin[index].pPool) ? nullptr : static_cast<const Pool*>(pBegin[index].pPool);
    }

    View_1408B1150 View() const;
};

// 0x00000001408B1150
View_1408B1150 Registry_1408B1150::View() const
{
    return [](auto*... cpools) { return (cpools && ...) ? View_1408B1150{ *cpools... } : View_1408B1150{}; }(
        assure<PoolA_1408B1150>(), assure<PoolB_1408B1150>(), assure<PoolC_1408B1150>());
}
