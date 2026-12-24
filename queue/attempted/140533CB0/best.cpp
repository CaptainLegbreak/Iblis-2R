// iblis: std:c++17
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct First_140533CB0
{
    int a00[4];
};
struct Second_140533CB0
{
    int a00[5];
};
using View_140533CB0 = entt::basic_view<entt::entity, entt::exclude_t<>, First_140533CB0, Second_140533CB0>;

// noalias (non-original): link-time code generation knew that it writes nothing.
__declspec(noalias) bool sub_0000000140534A50(const View_140533CB0::iterator* pIter);   // 0x0000000140534A50

// non-original: the library's own bodies, given again only to name the out-of-line valid() that the loop calls.
 template<> template<> inline entt::basic_view<entt::entity, entt::exclude_t<>, First_140533CB0, Second_140533CB0>::view_iterator<entt::basic_sparse_set<entt::entity>::iterator>::view_iterator(entt::basic_sparse_set<entt::entity>::iterator from, entt::basic_sparse_set<entt::entity>::iterator to, entt::basic_sparse_set<entt::entity>::iterator curr, unchecked_type other, const std::tuple<>& ignore) noexcept
    : first{from}, last{to}, it{curr}, unchecked{other}, filter{ignore}
{
    const auto nLast = entt::basic_sparse_set<entt::entity>::iterator() - last; if (nLast != entt::basic_sparse_set<entt::entity>::iterator() - it && !valid()) while (nLast != entt::basic_sparse_set<entt::entity>::iterator() - ++it && !sub_0000000140534A50(this));
}

// The iterator that a view without a smallest pool gives: the library's default constructor.
// 0x0000000140533CB0
View_140533CB0::iterator sub_0000000140533CB0()
{
    return View_140533CB0::iterator{};
}
