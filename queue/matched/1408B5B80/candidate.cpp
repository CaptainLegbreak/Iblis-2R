// iblis: std:c++17
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct First_1408B5B80
{
    int a00[4];
};
struct Second_1408B5B80
{
    int a00[5];
};
using View_1408B5B80 = entt::basic_view<entt::entity, entt::exclude_t<>, First_1408B5B80, Second_1408B5B80>;

// noalias (non-original): link-time code generation knew that it writes nothing.
__declspec(noalias) bool sub_0000000140534A50(const View_1408B5B80::iterator* pIter);   // 0x0000000140534A50
// iblis: differs the parameter is the library's iterator class here, a plain struct of the same layout in its own file

// non-original: the library's own bodies, given again only to name the out-of-line valid() that the constructor calls first, and to
// have the default constructor and begin() inlined.
template<> template<> __forceinline entt::basic_view<entt::entity, entt::exclude_t<>, First_1408B5B80, Second_1408B5B80>::view_iterator<entt::basic_sparse_set<entt::entity>::iterator>::view_iterator(entt::basic_sparse_set<entt::entity>::iterator from, entt::basic_sparse_set<entt::entity>::iterator to, entt::basic_sparse_set<entt::entity>::iterator curr, unchecked_type other, const std::tuple<>& ignore) noexcept
    : first{from}, last{to}, it{curr}, unchecked{other}, filter{ignore}
{
    if (it != to && !sub_0000000140534A50(this))
        while (++it != to && !valid());
}

// non-original: the library's own body, given again only to have it inlined and to name the default constructor
template<> __forceinline View_1408B5B80::iterator View_1408B5B80::begin() const
{
    return *this ? iterator{view->begin(), view->end(), view->begin(), unchecked(view), filter} : iterator{};
}

struct Each_1408B5B80
{
    View_1408B5B80 tView;                   // 0x00

    View_1408B5B80::iterator First() const;
};

// The first entity that has both components.
// 0x00000001408B5B80
View_1408B5B80::iterator Each_1408B5B80::First() const
{
    return tView.begin();
}
