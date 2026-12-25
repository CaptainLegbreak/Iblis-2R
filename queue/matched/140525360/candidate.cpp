// iblis: std:c++17
#include <tuple>
struct Owner;
struct First_140525360
{
    Owner* p00;                   // 0x00
    int a08[4];                             // 0x08
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int a20[4];                             // 0x20
};
struct Second_140525360
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
};
struct Event_140525360
{
    int a00[2];                             // 0x00
    int n08;                                // 0x08
};
struct Point
{
    float x, y, z;                          // 0x00
};
struct Ref;
struct SharedBlock;
extern SharedBlock* g_0000000141D276C0;   // 0x0000000141D276C0
extern SharedBlock* g_0000000141D27740;   // 0x0000000141D27740
extern SharedBlock* g_0000000141D27720;   // 0x0000000141D27720
void sub_00000001408E0B70(Owner* pThis, Ref** ppKey, bool bValue);   // 0x00000001408E0B70
// noalias (non-original): link-time code generation knew that it keeps no pointer to the value.
__declspec(noalias) bool sub_00000001408E0DA0(Owner* self, Ref** ref, const Point* value);   // 0x00000001408E0DA0

struct Visit_140525360
{
    void* p00;                              // 0x00
    const Event_140525360* pEvent;          // 0x08
    Point tValue;                           // 0x10
    int n1C;                                // 0x1C

    // __forceinline (non-original): the original has it in both loops.
    __forceinline void operator()(First_140525360& tFirst, Second_140525360& tSecond) const
    {
        if (tSecond.n04 != pEvent->n08)
            return;
        if (tFirst.n18 != -1)
            sub_00000001408E0B70(tFirst.p00, (Ref**)&g_0000000141D276C0, true);
        tFirst.n1C = tSecond.n04;
        tFirst.n18 = tSecond.n00;
        sub_00000001408E0DA0(tFirst.p00, (Ref**)&g_0000000141D27740, &tValue);
        sub_00000001408E0B70(tFirst.p00, (Ref**)&g_0000000141D27720, true);
    }
};

// non-original: std::apply for this visitor, only to have it inlined as the original has it.
namespace std
{
__forceinline void apply(Visit_140525360& tVisit, tuple<First_140525360&, Second_140525360&>&& tPack)
{
    tVisit(get<0>(tPack), get<1>(tPack));
}
}

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has both components.
// 0x0000000140525360
template void entt::basic_view<entt::entity, entt::exclude_t<>, First_140525360, Second_140525360>::each(Visit_140525360) const;
