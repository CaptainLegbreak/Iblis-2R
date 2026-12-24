// iblis: std:c++17
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct First_140844780
{
    int a00[4];
};
struct Second_140844780
{
    int a00[5];
};
using View_140844780 = entt::basic_view<entt::entity, entt::exclude_t<>, First_140844780, Second_140844780>;

// noalias (non-original): link-time code generation knew that it writes nothing.
__declspec(noalias) bool sub_00000001404C61B0(const View_140844780::iterator* pIter);   // 0x00000001404C61B0
// iblis: differs the parameter is the library's iterator class here, a plain struct of the same layout in its own file

// non-original: the library's own bodies, given again only to name the out-of-line valid() that the constructor calls first, and to
// have the default constructor and begin() inlined.
template<> template<> __forceinline entt::basic_view<entt::entity, entt::exclude_t<>, First_140844780, Second_140844780>::view_iterator<entt::basic_sparse_set<entt::entity>::iterator>::view_iterator(entt::basic_sparse_set<entt::entity>::iterator from, entt::basic_sparse_set<entt::entity>::iterator to, entt::basic_sparse_set<entt::entity>::iterator curr, unchecked_type other, const std::tuple<>& ignore) noexcept
    : first{from}, last{to}, it{curr}, unchecked{other}, filter{ignore}
{
    if (it != to && !sub_00000001404C61B0(this))
        while (++it != to && !valid());
}

// non-original: the library's own body, given again only to have it inlined and to name the default constructor
template<> __forceinline View_140844780::iterator View_140844780::begin() const
{
    return *this ? iterator{view->begin(), view->end(), view->begin(), unchecked(view), filter} : iterator{};
}

struct Each_140844780
{
    View_140844780 tView;                   // 0x00

    View_140844780::iterator First() const;
};

// The first entity that has both components.
// 0x0000000140844780
View_140844780::iterator Each_140844780::First() const
{
    return tView.begin();
}
