// iblis: std:c++17
// EnTT 3.6 (MIT): basic_registry::view<Component...>(exclude<...>) const, with the function object that makes the view out of line.
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

int sub_00000001401768B0();   // 0x00000001401768B0
int sub_0000000140178130();   // 0x0000000140178130
int sub_0000000140178190();   // 0x0000000140178190
int sub_00000001404CA380();   // 0x00000001404CA380
int sub_00000001404CA680();   // 0x00000001404CA680
int sub_00000001404CEBA0();   // 0x00000001404CEBA0
int sub_00000001404CED20();   // 0x00000001404CED20
int sub_000000014052D270();   // 0x000000014052D270
int sub_000000014054BB80();   // 0x000000014054BB80
extern int g_0000000141E7D6F4;   // 0x0000000141E7D6F4

struct Component0_140842D30 { int nValue; };
struct Component1_140842D30 { int nValue; };
struct Component2_140842D30 { int nValue; };
struct Component3_140842D30 { int nValue; };
struct Component4_140842D30 { int nValue; };
struct Component5_140842D30 { int nValue; };
struct Excluded0_140842D30 { int nValue; };
struct Excluded1_140842D30 { int nValue; };
struct Excluded2_140842D30 { int nValue; };
struct Excluded3_140842D30 { int nValue; };
struct Excluded4_140842D30 { int nValue; };

namespace entt
{
// Each component's index, from the function that hands it out once.
template<> struct type_seq<Component0_140842D30> { static id_type value() { return sub_00000001404CED20(); } };
template<> struct type_seq<Component1_140842D30> { static id_type value() { return sub_00000001401768B0(); } };
template<> struct type_seq<Component2_140842D30> { static id_type value() { return sub_000000014052D270(); } };
template<> struct type_seq<Component3_140842D30>
{
    static id_type value()
    {
        static const id_type nIndex = g_0000000141E7D6F4++;   // 0x0000000141E7E844
        return nIndex;
    }
};
template<> struct type_seq<Component4_140842D30>
{
    static id_type value()
    {
        static const id_type nIndex = g_0000000141E7D6F4++;   // 0x0000000141E7F1E0
        return nIndex;
    }
};
template<> struct type_seq<Component5_140842D30> { static id_type value() { return sub_00000001404CA680(); } };
template<> struct type_seq<Excluded0_140842D30> { static id_type value() { return sub_0000000140178190(); } };
template<> struct type_seq<Excluded1_140842D30> { static id_type value() { return sub_0000000140178130(); } };
template<> struct type_seq<Excluded2_140842D30> { static id_type value() { return sub_00000001404CEBA0(); } };
template<> struct type_seq<Excluded3_140842D30> { static id_type value() { return sub_00000001404CA380(); } };
template<> struct type_seq<Excluded4_140842D30> { static id_type value() { return sub_000000014054BB80(); } };
}

template <class T> using Storage = entt::constness_as_t<typename entt::storage_traits<entt::entity, std::remove_const_t<T>>::storage_type, T>;
using View_140842D30 = entt::basic_view<entt::entity, entt::exclude_t<Excluded0_140842D30, Excluded1_140842D30, Excluded2_140842D30, Excluded3_140842D30, Excluded4_140842D30>, const Component0_140842D30, const Component1_140842D30, const Component2_140842D30, const Component3_140842D30, const Component4_140842D30, const Component5_140842D30>;

struct MakeView_140843130
{
    View_140842D30 operator()(Storage<const Component0_140842D30>* pComponent0,
        Storage<const Component1_140842D30>* pComponent1,
        Storage<const Component2_140842D30>* pComponent2,
        Storage<const Component3_140842D30>* pComponent3,
        Storage<const Component4_140842D30>* pComponent4,
        Storage<const Component5_140842D30>* pComponent5,
        Storage<const Excluded0_140842D30>* pExcluded0,
        Storage<const Excluded1_140842D30>* pExcluded1,
        Storage<const Excluded2_140842D30>* pExcluded2,
        Storage<const Excluded3_140842D30>* pExcluded3,
        Storage<const Excluded4_140842D30>* pExcluded4) const;   // 0x0000000140843130
};

struct PoolData_140842D30
{
    void* aPoly[4];                         // 0x00
    void* pPool;                            // 0x20
};

struct Registry_140842D30
{
    PoolData_140842D30* pBegin;                    // 0x00
    PoolData_140842D30* pEnd;                      // 0x08

    template <class T> Storage<const T>* assure() const
    {
        const auto nIndex = entt::type_seq<T>::value();
        return (!(nIndex < (std::size_t)(pEnd - pBegin)) || !pBegin[nIndex].pPool) ? nullptr : static_cast<Storage<const T>*>(pBegin[nIndex].pPool);
    }
    View_140842D30 sub_0000000140842D30(void* pExclude) const;
};

// 0x0000000140842D30
View_140842D30 Registry_140842D30::sub_0000000140842D30(void* pExclude) const
{
    MakeView_140843130 tMake;
    return tMake(assure<Component0_140842D30>(), assure<Component1_140842D30>(), assure<Component2_140842D30>(), assure<Component3_140842D30>(), assure<Component4_140842D30>(), assure<Component5_140842D30>(), assure<Excluded0_140842D30>(), assure<Excluded1_140842D30>(), assure<Excluded2_140842D30>(), assure<Excluded3_140842D30>(), assure<Excluded4_140842D30>());
}
