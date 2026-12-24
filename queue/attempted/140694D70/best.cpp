// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

struct First_140694D70 { char a00[0x2C]; };
struct Second_140694D70 { char a00[0x60]; };

struct Visit_140694D70
{
    void* p00;                                 // 0x00

    void operator()(First_140694D70& tFirst, Second_140694D70& tSecond) const;
};

// std::apply for the visitor, which the original keeps out of line.
// noalias (non-original): link-time code generation knew that it keeps no pointer to the pack.
__declspec(noalias) void sub_0000000140695F70(Visit_140694D70& tVisit, std::tuple<First_140694D70&, Second_140694D70&>&& tPack);   // 0x0000000140695F70
namespace std
{
inline void apply(Visit_140694D70& tVisit, std::tuple<First_140694D70&, Second_140694D70&>&& tPack)
{
    sub_0000000140695F70(tVisit, std::move(tPack));
    // non-original: the visitor may still write to the pools, so nothing read from them survives the call.
    _ReadWriteBarrier();
}
}

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has both components.
// 0x0000000140694D70
template void entt::basic_view<entt::entity, entt::exclude_t<>, First_140694D70, Second_140694D70>::each(Visit_140694D70) const;
