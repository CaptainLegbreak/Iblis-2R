// iblis: std:c++17
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct First_14088F020
{
    int a00[4];
};
struct Second_14088F020
{
    int a00[5];
};
struct Third_14088F020
{
    int a00[6];
};
using View_14088F020 = entt::basic_view<entt::entity, entt::exclude_t<>, First_14088F020, Second_14088F020, Third_14088F020>;

// noalias (non-original): link-time code generation knew that it writes nothing.
__declspec(noalias) bool sub_0000000140819F00(const View_14088F020::iterator* pIter);   // 0x0000000140819F00
// iblis: differs the parameter is the library's iterator class here, a plain struct of the same layout in its own file

// non-original: the library's own bodies, given again only to name the out-of-line valid() that the constructor calls first, and to
// have the default constructor and begin() inlined.
template<> template<> __forceinline entt::basic_view<entt::entity, entt::exclude_t<>, First_14088F020, Second_14088F020, Third_14088F020>::view_iterator<entt::basic_sparse_set<entt::entity>::iterator>::view_iterator(entt::basic_sparse_set<entt::entity>::iterator from, entt::basic_sparse_set<entt::entity>::iterator to, entt::basic_sparse_set<entt::entity>::iterator curr, unchecked_type other, const std::tuple<>& ignore) noexcept
    : first{from}, last{to}, it{curr}, unchecked{other}, filter{ignore}
{
    if (it != to && !sub_0000000140819F00(this))
        while (++it != to && !valid());
}

// non-original: the library's own body, given again only to have it inlined and to name the default constructor
template<> __forceinline View_14088F020::iterator View_14088F020::begin() const
{
    return *this ? iterator{view->begin(), view->end(), view->begin(), unchecked(view), filter} : iterator{};
}

struct Each_14088F020
{
    View_14088F020 tView;                   // 0x00

    View_14088F020::iterator First() const;
};

// The first entity that has the three components.
// 0x000000014088F020
View_14088F020::iterator Each_14088F020::First() const
{
    return tView.begin();
}
