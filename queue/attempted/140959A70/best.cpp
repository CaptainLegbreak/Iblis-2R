// iblis: std:c++17
// EnTT 3.6 (MIT): basic_registry::view<Component...>(exclude<...>) const, with the function object that makes the view out of line.
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

int sub_00000001401B4200();   // 0x00000001401B4200
int sub_0000000140538C20();   // 0x0000000140538C20
int sub_0000000140538F20();   // 0x0000000140538F20
int sub_000000014053D440();   // 0x000000014053D440
int sub_000000014053D5C0();   // 0x000000014053D5C0
int sub_000000014059BBA0();   // 0x000000014059BBA0
int sub_00000001405BA650();   // 0x00000001405BA650
extern int g_0000000141F6C978;   // 0x0000000141F6C978

struct Component0_140959A70 { int nValue; };
struct Component1_140959A70 { int nValue; };
struct Component2_140959A70 { int nValue; };
struct Component3_140959A70 { int nValue; };
struct Component4_140959A70 { int nValue; };
struct Component5_140959A70 { int nValue; };
struct Component6_140959A70 { int nValue; };
struct Excluded0_140959A70 { int nValue; };
struct Excluded1_140959A70 { int nValue; };

namespace entt
{
// Each component's index, from the function that hands it out once.
template<> struct type_seq<Component0_140959A70> { static id_type value() { return sub_00000001401B4200(); } };
template<> struct type_seq<Component1_140959A70> { static id_type value() { return sub_000000014053D5C0(); } };
template<> struct type_seq<Component2_140959A70> { static id_type value() { return sub_00000001405BA650(); } };
template<> struct type_seq<Component3_140959A70> { static id_type value() { return sub_000000014059BBA0(); } };
template<> struct type_seq<Component4_140959A70>
{
    static id_type value()
    {
        static const id_type nIndex = g_0000000141F6C978++;   // 0x0000000141F6DA9C
        return nIndex;
    }
};
template<> struct type_seq<Component5_140959A70>
{
    static id_type value()
    {
        static const id_type nIndex = g_0000000141F6C978++;   // 0x0000000141F6E450
        return nIndex;
    }
};
template<> struct type_seq<Component6_140959A70> { static id_type value() { return sub_0000000140538F20(); } };
template<> struct type_seq<Excluded0_140959A70> { static id_type value() { return sub_000000014053D440(); } };
template<> struct type_seq<Excluded1_140959A70> { static id_type value() { return sub_0000000140538C20(); } };
}

template <class T> using Storage = entt::constness_as_t<typename entt::storage_traits<entt::entity, std::remove_const_t<T>>::storage_type, T>;
using View_140959A70 = entt::basic_view<entt::entity, entt::exclude_t<Excluded0_140959A70, Excluded1_140959A70>, const Component0_140959A70, const Component1_140959A70, const Component2_140959A70, const Component3_140959A70, const Component4_140959A70, const Component5_140959A70, const Component6_140959A70>;

struct MakeView_140959DC0
{
    View_140959A70 operator()(Storage<const Component0_140959A70>* pComponent0,
        Storage<const Component1_140959A70>* pComponent1,
        Storage<const Component2_140959A70>* pComponent2,
        Storage<const Component3_140959A70>* pComponent3,
        Storage<const Component4_140959A70>* pComponent4,
        Storage<const Component5_140959A70>* pComponent5,
        Storage<const Component6_140959A70>* pComponent6,
        Storage<const Excluded0_140959A70>* pExcluded0,
        Storage<const Excluded1_140959A70>* pExcluded1) const;   // 0x0000000140959DC0
};

struct PoolData_140959A70
{
    void* aPoly[4];                         // 0x00
    void* pPool;                            // 0x20
};

struct Registry_140959A70
{
    PoolData_140959A70* pBegin;                    // 0x00
    PoolData_140959A70* pEnd;                      // 0x08

    template <class T> Storage<const T>* assure() const
    {
        const auto nIndex = entt::type_seq<T>::value();
        return (!(nIndex < (std::size_t)(pEnd - pBegin)) || !pBegin[nIndex].pPool) ? nullptr : static_cast<Storage<const T>*>(pBegin[nIndex].pPool);
    }
    View_140959A70 sub_0000000140959A70(void* pExclude) const;
};

// 0x0000000140959A70
View_140959A70 Registry_140959A70::sub_0000000140959A70(void* pExclude) const
{
    // non-original: the function object is empty and its address, never read, was dropped at link time
    const MakeView_140959DC0* pMake = nullptr;
    return (*pMake)(assure<Component0_140959A70>(), assure<Component1_140959A70>(), assure<Component2_140959A70>(), assure<Component3_140959A70>(), assure<Component4_140959A70>(), assure<Component5_140959A70>(), assure<Component6_140959A70>(), assure<Excluded0_140959A70>(), assure<Excluded1_140959A70>());
}
