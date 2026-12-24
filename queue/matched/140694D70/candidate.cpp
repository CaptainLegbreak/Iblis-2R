// iblis: std:c++17
#include <cstdint>
#include <tuple>

struct First_140694D70 { char a00[0x2C]; };
struct Second_140694D70 { char a00[0x60]; };

struct Visit_140694D70
{
    void* p00;                                 // 0x00

    void operator()(First_140694D70& tFirst, Second_140694D70& tSecond) const;
};

// The references that the walk hands to the visitor, as std::tuple lays them out.
struct Pack_140694D70
{
    Second_140694D70* pSecond;                 // 0x00
    First_140694D70* pFirst;                   // 0x08
};

// std::apply for the visitor, which the original keeps out of line.
// The pack is taken by value: link-time code generation knew that nothing keeps its address.
void sub_0000000140695F70(Visit_140694D70& tVisit, Pack_140694D70 tPack);   // 0x0000000140695F70
namespace std
{
inline void apply(Visit_140694D70& tVisit, std::tuple<First_140694D70&, Second_140694D70&>&& tPack)
{
    sub_0000000140695F70(tVisit, reinterpret_cast<Pack_140694D70&>(tPack));
}
}

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has both components.
// 0x0000000140694D70
template void entt::basic_view<entt::entity, entt::exclude_t<>, First_140694D70, Second_140694D70>::each(Visit_140694D70) const;
