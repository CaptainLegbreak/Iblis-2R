// iblis: std:c++17
// EnTT 3.6 (MIT): basic_registry::view<Component...>(exclude<...>) const, with the function object that makes the view out of line.
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

int sub_00000001401B4200();   // 0x00000001401B4200
int sub_0000000140538C20();   // 0x0000000140538C20
int sub_0000000140538F20();   // 0x0000000140538F20
int sub_000000014053D440();   // 0x000000014053D440
int sub_000000014053D5C0();   // 0x000000014053D5C0
int sub_000000014059B830();   // 0x000000014059B830
int sub_000000014059C310();   // 0x000000014059C310
int sub_00000001405B9450();   // 0x00000001405B9450
int sub_00000001405B9510();   // 0x00000001405B9510
int sub_00000001405B9C90();   // 0x00000001405B9C90
int sub_00000001405BA4D0();   // 0x00000001405BA4D0
int sub_00000001405BA650();   // 0x00000001405BA650

struct Component0_140962CB0 { int nValue; };
struct Component1_140962CB0 { int nValue; };
struct Component2_140962CB0 { int nValue; };
struct Component3_140962CB0 { int nValue; };
struct Excluded0_140962CB0 { int nValue; };
struct Excluded1_140962CB0 { int nValue; };
struct Excluded2_140962CB0 { int nValue; };
struct Excluded3_140962CB0 { int nValue; };
struct Excluded4_140962CB0 { int nValue; };
struct Excluded5_140962CB0 { int nValue; };
struct Excluded6_140962CB0 { int nValue; };
struct Excluded7_140962CB0 { int nValue; };

namespace entt
{
// Each component's index, from the function that hands it out once.
template<> struct type_seq<Component0_140962CB0> { static id_type value() { return sub_00000001401B4200(); } };
template<> struct type_seq<Component1_140962CB0> { static id_type value() { return sub_000000014053D5C0(); } };
template<> struct type_seq<Component2_140962CB0> { static id_type value() { return sub_0000000140538F20(); } };
template<> struct type_seq<Component3_140962CB0> { static id_type value() { return sub_000000014059B830(); } };
template<> struct type_seq<Excluded0_140962CB0> { static id_type value() { return sub_00000001405B9C90(); } };
template<> struct type_seq<Excluded1_140962CB0> { static id_type value() { return sub_00000001405B9510(); } };
template<> struct type_seq<Excluded2_140962CB0> { static id_type value() { return sub_000000014053D440(); } };
template<> struct type_seq<Excluded3_140962CB0> { static id_type value() { return sub_0000000140538C20(); } };
template<> struct type_seq<Excluded4_140962CB0> { static id_type value() { return sub_000000014059C310(); } };
template<> struct type_seq<Excluded5_140962CB0> { static id_type value() { return sub_00000001405BA650(); } };
template<> struct type_seq<Excluded6_140962CB0> { static id_type value() { return sub_00000001405BA4D0(); } };
template<> struct type_seq<Excluded7_140962CB0> { static id_type value() { return sub_00000001405B9450(); } };
}

template <class T> using Storage = entt::constness_as_t<typename entt::storage_traits<entt::entity, std::remove_const_t<T>>::storage_type, T>;
using View_140962CB0 = entt::basic_view<entt::entity, entt::exclude_t<Excluded0_140962CB0, Excluded1_140962CB0, Excluded2_140962CB0, Excluded3_140962CB0, Excluded4_140962CB0, Excluded5_140962CB0, Excluded6_140962CB0, Excluded7_140962CB0>, const Component0_140962CB0, const Component1_140962CB0, const Component2_140962CB0, const Component3_140962CB0>;

struct MakeView_140963070
{
    View_140962CB0 operator()(Storage<const Component0_140962CB0>* pComponent0,
        Storage<const Component1_140962CB0>* pComponent1,
        Storage<const Component2_140962CB0>* pComponent2,
        Storage<const Component3_140962CB0>* pComponent3,
        Storage<const Excluded0_140962CB0>* pExcluded0,
        Storage<const Excluded1_140962CB0>* pExcluded1,
        Storage<const Excluded2_140962CB0>* pExcluded2,
        Storage<const Excluded3_140962CB0>* pExcluded3,
        Storage<const Excluded4_140962CB0>* pExcluded4,
        Storage<const Excluded5_140962CB0>* pExcluded5,
        Storage<const Excluded6_140962CB0>* pExcluded6,
        Storage<const Excluded7_140962CB0>* pExcluded7) const;   // 0x0000000140963070
};

struct PoolData_140962CB0
{
    void* aPoly[4];                         // 0x00
    void* pPool;                            // 0x20
};

struct Registry_140962CB0
{
    PoolData_140962CB0* pBegin;                    // 0x00
    PoolData_140962CB0* pEnd;                      // 0x08

    template <class T> Storage<const T>* assure() const
    {
        const auto nIndex = entt::type_seq<T>::value();
        return (!(nIndex < (std::size_t)(pEnd - pBegin)) || !pBegin[nIndex].pPool) ? nullptr : static_cast<Storage<const T>*>(pBegin[nIndex].pPool);
    }
    View_140962CB0 sub_0000000140962CB0(void* pExclude) const;
};

// 0x0000000140962CB0
View_140962CB0 Registry_140962CB0::sub_0000000140962CB0(void* pExclude) const
{
    // non-original: the function object is empty and its address, never read, was dropped at link time
    const MakeView_140963070* pMake = nullptr;
    return (*pMake)(assure<Component0_140962CB0>(), assure<Component1_140962CB0>(), assure<Component2_140962CB0>(), assure<Component3_140962CB0>(), assure<Excluded0_140962CB0>(), assure<Excluded1_140962CB0>(), assure<Excluded2_140962CB0>(), assure<Excluded3_140962CB0>(), assure<Excluded4_140962CB0>(), assure<Excluded5_140962CB0>(), assure<Excluded6_140962CB0>(), assure<Excluded7_140962CB0>());
}
