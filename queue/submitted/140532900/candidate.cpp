// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::candidate() const, for a view of 140 components: the
// smallest of the pools drives the iteration.
#include <algorithm>
#include <tuple>
#include <utility>

struct Packed_140532900
{
    int* pBegin;
    int* pEnd;
    int* pCapacity;
    unsigned long long size() const { return (unsigned long long)(pEnd - pBegin); }
};
// entt::basic_sparse_set
struct SparseSet_140532900
{
    void* pVtbl;                    // 0x00
    void* aSparse[3];               // 0x08
    Packed_140532900 packed;        // 0x20

    unsigned long long size() const { return packed.size(); }
};
// The pool of the view's component number I; the components' own names aren't known.
template <unsigned long long I>
struct Pool_140532900 : SparseSet_140532900
{
};

template <typename Sequence>
struct Pools_140532900;
template <unsigned long long... I>
struct Pools_140532900<std::index_sequence<I...>>
{
    using Type = std::tuple<const Pool_140532900<I>*...>;
};

struct View_140532900
{
    const Pools_140532900<std::make_index_sequence<140>>::Type pools;   // 0x000

    template <typename... Pool>
    static __forceinline const SparseSet_140532900* Smallest(const std::tuple<const Pool*...>& pools)
    {
        return (std::min)({ static_cast<const SparseSet_140532900*>(std::get<const Pool*>(pools))... },
                          [](const auto* lhs, const auto* rhs) { return lhs->size() < rhs->size(); });
    }

    const SparseSet_140532900* candidate() const;
};

// 0x0000000140532900
const SparseSet_140532900* View_140532900::candidate() const
{
    return Smallest(pools);
}
