// iblis: std:c++17
// EnTT 3.6 (MIT): basic_registry::view<Component...>(exclude<...>) const, with the function object that makes the view out of line.
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

int sub_00000001401768B0();   // 0x00000001401768B0
int sub_00000001404CA380();   // 0x00000001404CA380
int sub_00000001404CA680();   // 0x00000001404CA680
int sub_00000001404CEBA0();   // 0x00000001404CEBA0
int sub_00000001404CED20();   // 0x00000001404CED20
int sub_000000014052D270();   // 0x000000014052D270
int sub_000000014054BB80();   // 0x000000014054BB80
extern int g_0000000141E7D6F4;   // 0x0000000141E7D6F4

struct Component0_1408E6D40 { int nValue; };
struct Component1_1408E6D40 { int nValue; };
struct Component2_1408E6D40 { int nValue; };
struct Component3_1408E6D40 { int nValue; };
struct Component4_1408E6D40 { int nValue; };
struct Component5_1408E6D40 { int nValue; };
struct Component6_1408E6D40 { int nValue; };
struct Excluded0_1408E6D40 { int nValue; };
struct Excluded1_1408E6D40 { int nValue; };

namespace entt
{
// Each component's index, from the function that hands it out once.
template<> struct type_seq<Component0_1408E6D40> { static id_type value() { return sub_00000001401768B0(); } };
template<> struct type_seq<Component1_1408E6D40> { static id_type value() { return sub_00000001404CED20(); } };
template<> struct type_seq<Component2_1408E6D40> { static id_type value() { return sub_000000014054BB80(); } };
template<> struct type_seq<Component3_1408E6D40> { static id_type value() { return sub_000000014052D270(); } };
template<> struct type_seq<Component4_1408E6D40>
{
    static id_type value()
    {
        static const id_type nIndex = g_0000000141E7D6F4++;   // 0x0000000141E7E844
        return nIndex;
    }
};
template<> struct type_seq<Component5_1408E6D40>
{
    static id_type value()
    {
        static const id_type nIndex = g_0000000141E7D6F4++;   // 0x0000000141E7F1E0
        return nIndex;
    }
};
template<> struct type_seq<Component6_1408E6D40> { static id_type value() { return sub_00000001404CA680(); } };
template<> struct type_seq<Excluded0_1408E6D40> { static id_type value() { return sub_00000001404CEBA0(); } };
template<> struct type_seq<Excluded1_1408E6D40> { static id_type value() { return sub_00000001404CA380(); } };
}

template <class T> using Storage = entt::constness_as_t<typename entt::storage_traits<entt::entity, std::remove_const_t<T>>::storage_type, T>;
using View_1408E6D40 = entt::basic_view<entt::entity, entt::exclude_t<Excluded0_1408E6D40, Excluded1_1408E6D40>, const Component0_1408E6D40, const Component1_1408E6D40, const Component2_1408E6D40, const Component3_1408E6D40, const Component4_1408E6D40, const Component5_1408E6D40, const Component6_1408E6D40>;

struct MakeView_1408E7090
{
    View_1408E6D40 operator()(Storage<const Component0_1408E6D40>* pComponent0,
        Storage<const Component1_1408E6D40>* pComponent1,
        Storage<const Component2_1408E6D40>* pComponent2,
        Storage<const Component3_1408E6D40>* pComponent3,
        Storage<const Component4_1408E6D40>* pComponent4,
        Storage<const Component5_1408E6D40>* pComponent5,
        Storage<const Component6_1408E6D40>* pComponent6,
        Storage<const Excluded0_1408E6D40>* pExcluded0,
        Storage<const Excluded1_1408E6D40>* pExcluded1) const;   // 0x00000001408E7090
};

struct PoolData_1408E6D40
{
    void* aPoly[4];                         // 0x00
    void* pPool;                            // 0x20
};

struct Registry_1408E6D40
{
    PoolData_1408E6D40* pBegin;                    // 0x00
    PoolData_1408E6D40* pEnd;                      // 0x08

    template <class T> Storage<const T>* assure() const
    {
        const auto nIndex = entt::type_seq<T>::value();
        return (!(nIndex < (std::size_t)(pEnd - pBegin)) || !pBegin[nIndex].pPool) ? nullptr : static_cast<Storage<const T>*>(pBegin[nIndex].pPool);
    }
    View_1408E6D40 sub_00000001408E6D40(void* pExclude) const;
};

// 0x00000001408E6D40
View_1408E6D40 Registry_1408E6D40::sub_00000001408E6D40(void* pExclude) const
{
    // non-original: the function object is empty and its address, never read, was dropped at link time
    const MakeView_1408E7090* pMake = nullptr;
    return (*pMake)(assure<Component0_1408E6D40>(), assure<Component1_1408E6D40>(), assure<Component2_1408E6D40>(), assure<Component3_1408E6D40>(), assure<Component4_1408E6D40>(), assure<Component5_1408E6D40>(), assure<Component6_1408E6D40>(), assure<Excluded0_1408E6D40>(), assure<Excluded1_1408E6D40>());
}
