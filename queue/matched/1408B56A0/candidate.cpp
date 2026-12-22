// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<Exclude>, Component>::begin: an iterator to the first entity of the
// component's pool that doesn't have the excluded one, or an empty iterator for an invalid view.
#include <intrin.h>
#include <cstdint>
#include <algorithm>
#include <array>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

typedef entt::basic_sparse_set<entt::entity> Set_1408B56A0;

// non-original: the library's view and its iterator, written out as plain classes with the library's own bodies, so the
// iterator's default constructor, which the original calls, has a name a marker can go on
struct Iterator_1408B56A0
{
    typedef std::array<const Set_1408B56A0*, 0> Unchecked;

    Set_1408B56A0::iterator first;                      // 0x00
    Set_1408B56A0::iterator last;                       // 0x10
    Set_1408B56A0::iterator it;                         // 0x20
    Unchecked unchecked;                                // 0x30
    std::tuple<const Set_1408B56A0*> filter;            // 0x38

    Iterator_1408B56A0() noexcept;   // 0x00000001408B76A0
    Iterator_1408B56A0(Set_1408B56A0::iterator from, Set_1408B56A0::iterator to, Set_1408B56A0::iterator curr, Unchecked other,
        const std::tuple<const Set_1408B56A0*>& ignore) noexcept
        : first{from}, last{to}, it{curr}, unchecked{other}, filter{ignore}
    {
        if (it != last && !Valid())
            ++(*this);
    }

    bool Valid() const
    {
        const auto entt = *it;
        return std::all_of(unchecked.cbegin(), unchecked.cend(), [entt](const Set_1408B56A0* curr) { return curr->contains(entt); })
            && !std::get<0>(filter)->contains(entt);
    }
    Iterator_1408B56A0& operator++() noexcept
    {
        while (++it != last && !Valid());
        return *this;
    }
};

struct View_1408B56A0
{
    std::tuple<Set_1408B56A0*> pools;                   // 0x00
    std::tuple<const Set_1408B56A0*> filter;            // 0x08
    mutable const Set_1408B56A0* view;                  // 0x10

    Iterator_1408B56A0::Unchecked Unchecked(const Set_1408B56A0* cpool) const
    {
        std::size_t pos{};
        Iterator_1408B56A0::Unchecked other{};
        static_cast<void>(std::get<0>(pools) == cpool ? nullptr : (other[pos] = std::get<0>(pools), other[pos++]));
        return other;
    }
    Iterator_1408B56A0 Begin() const;
};

// 0x00000001408B56A0
Iterator_1408B56A0 View_1408B56A0::Begin() const
{
    return view != nullptr ? Iterator_1408B56A0{view->begin(), view->end(), view->begin(), Unchecked(view), filter} : Iterator_1408B56A0{};
}
