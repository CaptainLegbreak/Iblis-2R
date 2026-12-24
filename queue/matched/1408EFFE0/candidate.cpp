// iblis: std:c++17
// EnTT 3.6 (MIT): basic_registry::view<Component...>(exclude<...>) const, with the function object that makes the view out of line.
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

int sub_00000001401768B0();   // 0x00000001401768B0
int sub_00000001404CA380();   // 0x00000001404CA380
int sub_00000001404CA680();   // 0x00000001404CA680
int sub_00000001404CEBA0();   // 0x00000001404CEBA0
int sub_00000001404CED20();   // 0x00000001404CED20
int sub_000000014052CF00();   // 0x000000014052CF00
int sub_000000014052D9E0();   // 0x000000014052D9E0
int sub_000000014054A980();   // 0x000000014054A980
int sub_000000014054AA40();   // 0x000000014054AA40
int sub_000000014054B1C0();   // 0x000000014054B1C0
int sub_000000014054BA00();   // 0x000000014054BA00
int sub_000000014054BB80();   // 0x000000014054BB80

struct Component0_1408EFFE0 { int nValue; };
struct Component1_1408EFFE0 { int nValue; };
struct Component2_1408EFFE0 { int nValue; };
struct Component3_1408EFFE0 { int nValue; };
struct Excluded0_1408EFFE0 { int nValue; };
struct Excluded1_1408EFFE0 { int nValue; };
struct Excluded2_1408EFFE0 { int nValue; };
struct Excluded3_1408EFFE0 { int nValue; };
struct Excluded4_1408EFFE0 { int nValue; };
struct Excluded5_1408EFFE0 { int nValue; };
struct Excluded6_1408EFFE0 { int nValue; };
struct Excluded7_1408EFFE0 { int nValue; };

namespace entt
{
// Each component's index, from the function that hands it out once.
template<> struct type_seq<Component0_1408EFFE0> { static id_type value() { return sub_00000001401768B0(); } };
template<> struct type_seq<Component1_1408EFFE0> { static id_type value() { return sub_00000001404CED20(); } };
template<> struct type_seq<Component2_1408EFFE0> { static id_type value() { return sub_00000001404CA680(); } };
template<> struct type_seq<Component3_1408EFFE0> { static id_type value() { return sub_000000014052CF00(); } };
template<> struct type_seq<Excluded0_1408EFFE0> { static id_type value() { return sub_000000014054B1C0(); } };
template<> struct type_seq<Excluded1_1408EFFE0> { static id_type value() { return sub_000000014054AA40(); } };
template<> struct type_seq<Excluded2_1408EFFE0> { static id_type value() { return sub_00000001404CEBA0(); } };
template<> struct type_seq<Excluded3_1408EFFE0> { static id_type value() { return sub_00000001404CA380(); } };
template<> struct type_seq<Excluded4_1408EFFE0> { static id_type value() { return sub_000000014052D9E0(); } };
template<> struct type_seq<Excluded5_1408EFFE0> { static id_type value() { return sub_000000014054BB80(); } };
template<> struct type_seq<Excluded6_1408EFFE0> { static id_type value() { return sub_000000014054BA00(); } };
template<> struct type_seq<Excluded7_1408EFFE0> { static id_type value() { return sub_000000014054A980(); } };
}

template <class T> using Storage = entt::constness_as_t<typename entt::storage_traits<entt::entity, std::remove_const_t<T>>::storage_type, T>;
using View_1408EFFE0 = entt::basic_view<entt::entity, entt::exclude_t<Excluded0_1408EFFE0, Excluded1_1408EFFE0, Excluded2_1408EFFE0, Excluded3_1408EFFE0, Excluded4_1408EFFE0, Excluded5_1408EFFE0, Excluded6_1408EFFE0, Excluded7_1408EFFE0>, const Component0_1408EFFE0, const Component1_1408EFFE0, const Component2_1408EFFE0, const Component3_1408EFFE0>;

struct MakeView_1408F03A0
{
    View_1408EFFE0 operator()(Storage<const Component0_1408EFFE0>* pComponent0,
        Storage<const Component1_1408EFFE0>* pComponent1,
        Storage<const Component2_1408EFFE0>* pComponent2,
        Storage<const Component3_1408EFFE0>* pComponent3,
        Storage<const Excluded0_1408EFFE0>* pExcluded0,
        Storage<const Excluded1_1408EFFE0>* pExcluded1,
        Storage<const Excluded2_1408EFFE0>* pExcluded2,
        Storage<const Excluded3_1408EFFE0>* pExcluded3,
        Storage<const Excluded4_1408EFFE0>* pExcluded4,
        Storage<const Excluded5_1408EFFE0>* pExcluded5,
        Storage<const Excluded6_1408EFFE0>* pExcluded6,
        Storage<const Excluded7_1408EFFE0>* pExcluded7) const;   // 0x00000001408F03A0
};

struct PoolData_1408EFFE0
{
    void* aPoly[4];                         // 0x00
    void* pPool;                            // 0x20
};

struct Registry_1408EFFE0
{
    PoolData_1408EFFE0* pBegin;                    // 0x00
    PoolData_1408EFFE0* pEnd;                      // 0x08

    template <class T> Storage<const T>* assure() const
    {
        const auto nIndex = entt::type_seq<T>::value();
        return (!(nIndex < (std::size_t)(pEnd - pBegin)) || !pBegin[nIndex].pPool) ? nullptr : static_cast<Storage<const T>*>(pBegin[nIndex].pPool);
    }
    View_1408EFFE0 sub_00000001408EFFE0(void* pExclude) const;
};

// 0x00000001408EFFE0
View_1408EFFE0 Registry_1408EFFE0::sub_00000001408EFFE0(void* pExclude) const
{
    // non-original: the function object is empty and its address, never read, was dropped at link time
    const MakeView_1408F03A0* pMake = nullptr;
    return (*pMake)(assure<Component0_1408EFFE0>(), assure<Component1_1408EFFE0>(), assure<Component2_1408EFFE0>(), assure<Component3_1408EFFE0>(), assure<Excluded0_1408EFFE0>(), assure<Excluded1_1408EFFE0>(), assure<Excluded2_1408EFFE0>(), assure<Excluded3_1408EFFE0>(), assure<Excluded4_1408EFFE0>(), assure<Excluded5_1408EFFE0>(), assure<Excluded6_1408EFFE0>(), assure<Excluded7_1408EFFE0>());
}
