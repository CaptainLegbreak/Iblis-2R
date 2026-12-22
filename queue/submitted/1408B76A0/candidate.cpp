// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<Exclude>, Component>::view_iterator: the default constructor, which
// passes empty parts to the ordinary one.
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
// iterator's constructor and test have names a marker can go on
namespace
{
struct Iterator_1408B56A0
{
    typedef std::array<const Set_1408B56A0*, 0> Unchecked;

    Set_1408B56A0::iterator first;                      // 0x00
    Set_1408B56A0::iterator last;                       // 0x10
    Set_1408B56A0::iterator it;                         // 0x20
    Unchecked unchecked;                                // 0x30
    std::tuple<const Set_1408B56A0*> filter;            // 0x38

    Iterator_1408B56A0() noexcept;
    inline Iterator_1408B56A0(Set_1408B56A0::iterator from, Set_1408B56A0::iterator to, Set_1408B56A0::iterator curr, Unchecked other,
        const std::tuple<const Set_1408B56A0*>& ignore) noexcept
        : first{from}, last{to}, it{curr}, unchecked{other}, filter{ignore}
    {
        if (it != last && !Test())
            ++(*this);
    }

    __forceinline bool Test() const
    {
        const auto entt = *it;
        return std::all_of(unchecked.cbegin(), unchecked.cend(), [entt](const Set_1408B56A0* curr) { return curr->contains(entt); })
            && !std::get<0>(filter)->contains(entt);
    }
    // The verified test, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
    bool Valid() const;
    Iterator_1408B56A0& operator++() noexcept
    {
        while (++it != last && !Valid());
        return *this;
    }
};

// 0x00000001408B7750
__declspec(noinline) bool Iterator_1408B56A0::Valid() const
{
    return Test();
}
}

// 0x00000001408B76A0
Iterator_1408B56A0::Iterator_1408B56A0() noexcept
    : Iterator_1408B56A0{ {}, {}, {}, {}, {} }
{
}

// non-original: refers to the constructor, so the compiler emits it
Iterator_1408B56A0 Use() { return Iterator_1408B56A0(); }
