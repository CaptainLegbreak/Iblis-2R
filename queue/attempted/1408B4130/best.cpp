// iblis: std:c++17
// EnTT 3.6 (MIT): basic_registry::view<Component...>(exclude<...>) const, with the function object that makes the view out of line.
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

int sub_00000001401B4200();   // 0x00000001401B4200
int sub_00000001401B5A80();   // 0x00000001401B5A80
int sub_00000001401B5AE0();   // 0x00000001401B5AE0
int sub_0000000140538C20();   // 0x0000000140538C20
int sub_0000000140538F20();   // 0x0000000140538F20
int sub_000000014053D440();   // 0x000000014053D440
int sub_000000014053D5C0();   // 0x000000014053D5C0
int sub_000000014059BBA0();   // 0x000000014059BBA0
int sub_00000001405BA650();   // 0x00000001405BA650
extern int g_0000000141F6C978;   // 0x0000000141F6C978

struct Component0_1408B4130 { int nValue; };
struct Component1_1408B4130 { int nValue; };
struct Component2_1408B4130 { int nValue; };
struct Component3_1408B4130 { int nValue; };
struct Component4_1408B4130 { int nValue; };
struct Component5_1408B4130 { int nValue; };
struct Excluded0_1408B4130 { int nValue; };
struct Excluded1_1408B4130 { int nValue; };
struct Excluded2_1408B4130 { int nValue; };
struct Excluded3_1408B4130 { int nValue; };
struct Excluded4_1408B4130 { int nValue; };

namespace entt
{
// Each component's index, from the function that hands it out once.
template<> struct type_seq<Component0_1408B4130> { static id_type value() { return sub_000000014053D5C0(); } };
template<> struct type_seq<Component1_1408B4130> { static id_type value() { return sub_00000001401B4200(); } };
template<> struct type_seq<Component2_1408B4130> { static id_type value() { return sub_000000014059BBA0(); } };
template<> struct type_seq<Component3_1408B4130>
{
    static id_type value()
    {
        static const id_type nIndex = g_0000000141F6C978++;   // 0x0000000141F6DA9C
        return nIndex;
    }
};
template<> struct type_seq<Component4_1408B4130>
{
    static id_type value()
    {
        static const id_type nIndex = g_0000000141F6C978++;   // 0x0000000141F6E450
        return nIndex;
    }
};
template<> struct type_seq<Component5_1408B4130> { static id_type value() { return sub_0000000140538F20(); } };
template<> struct type_seq<Excluded0_1408B4130> { static id_type value() { return sub_00000001401B5AE0(); } };
template<> struct type_seq<Excluded1_1408B4130> { static id_type value() { return sub_00000001401B5A80(); } };
template<> struct type_seq<Excluded2_1408B4130> { static id_type value() { return sub_000000014053D440(); } };
template<> struct type_seq<Excluded3_1408B4130> { static id_type value() { return sub_0000000140538C20(); } };
template<> struct type_seq<Excluded4_1408B4130> { static id_type value() { return sub_00000001405BA650(); } };
}

template <class T> using Storage = entt::constness_as_t<typename entt::storage_traits<entt::entity, std::remove_const_t<T>>::storage_type, T>;
using View_1408B4130 = entt::basic_view<entt::entity, entt::exclude_t<Excluded0_1408B4130, Excluded1_1408B4130, Excluded2_1408B4130, Excluded3_1408B4130, Excluded4_1408B4130>, const Component0_1408B4130, const Component1_1408B4130, const Component2_1408B4130, const Component3_1408B4130, const Component4_1408B4130, const Component5_1408B4130>;

struct MakeView_1408B4530
{
    View_1408B4130 operator()(Storage<const Component0_1408B4130>* pComponent0,
        Storage<const Component1_1408B4130>* pComponent1,
        Storage<const Component2_1408B4130>* pComponent2,
        Storage<const Component3_1408B4130>* pComponent3,
        Storage<const Component4_1408B4130>* pComponent4,
        Storage<const Component5_1408B4130>* pComponent5,
        Storage<const Excluded0_1408B4130>* pExcluded0,
        Storage<const Excluded1_1408B4130>* pExcluded1,
        Storage<const Excluded2_1408B4130>* pExcluded2,
        Storage<const Excluded3_1408B4130>* pExcluded3,
        Storage<const Excluded4_1408B4130>* pExcluded4) const;   // 0x00000001408B4530
};

struct PoolData_1408B4130
{
    void* aPoly[4];                         // 0x00
    void* pPool;                            // 0x20
};

struct Registry_1408B4130
{
    PoolData_1408B4130* pBegin;                    // 0x00
    PoolData_1408B4130* pEnd;                      // 0x08

    template <class T> Storage<const T>* assure() const
    {
        const auto nIndex = entt::type_seq<T>::value();
        return (!(nIndex < (std::size_t)(pEnd - pBegin)) || !pBegin[nIndex].pPool) ? nullptr : static_cast<Storage<const T>*>(pBegin[nIndex].pPool);
    }
    View_1408B4130 sub_00000001408B4130(void* pExclude) const;
};

// 0x00000001408B4130
View_1408B4130 Registry_1408B4130::sub_00000001408B4130(void* pExclude) const
{
    MakeView_1408B4530 tMake;
    return tMake(assure<Component0_1408B4130>(), assure<Component1_1408B4130>(), assure<Component2_1408B4130>(), assure<Component3_1408B4130>(), assure<Component4_1408B4130>(), assure<Component5_1408B4130>(), assure<Excluded0_1408B4130>(), assure<Excluded1_1408B4130>(), assure<Excluded2_1408B4130>(), assure<Excluded3_1408B4130>(), assure<Excluded4_1408B4130>());
}
