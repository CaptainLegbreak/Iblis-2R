// iblis: std:c++17
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct First_140532CB0
{
    int a00[4];
};
struct Second_140532CB0
{
    int a00[5];
};
using View_140532CB0 = entt::basic_view<entt::entity, entt::exclude_t<>, First_140532CB0, Second_140532CB0>;

// The iterator of a view without a smallest pool: the library's default constructor.
View_140532CB0::iterator sub_0000000140533CB0();   // 0x0000000140533CB0

// non-original: the library's own body, given again only to have it inlined and to name the default constructor
template<> __forceinline View_140532CB0::iterator View_140532CB0::begin() const
{
    return *this ? iterator{view->begin(), view->end(), view->begin(), unchecked(view), filter} : sub_0000000140533CB0();
}

struct Each_140532CB0
{
    View_140532CB0 tView;                   // 0x00

    View_140532CB0::iterator First() const;
};

// The first entity that has both components.
// 0x0000000140532CB0
View_140532CB0::iterator Each_140532CB0::First() const
{
    return tView.begin();
}
