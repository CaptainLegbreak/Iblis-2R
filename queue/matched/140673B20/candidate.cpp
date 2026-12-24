// EnTT 3.6 (MIT) internal::invoke for a function reflected with meta_factory::func: casts the arguments and calls it.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Arg1_140673B20;
enum class Arg2_140673B20 : int;
struct Arg3_140673B20
{
    void* pValue;
};
struct Arg4_140673B20
{
    unsigned long long value;
    Arg4_140673B20(const Arg4_140673B20& other) : value(other.value) {}
};
struct Result_140673B20
{
    float value;
};

template<> const void* entt::any::basic_vtable<Result_140673B20>(const operation, const any&, const void*);   // 0x000000014068DD00
template<> entt::internal::meta_type_node* entt::internal::meta_node<Result_140673B20>::resolve() noexcept;   // 0x00000001406772A0
template<> bool entt::meta_any::allow_cast<Arg1_140673B20*>();   // 0x00000001405354C0
template<> Arg1_140673B20* const* entt::meta_any::try_cast<Arg1_140673B20* const>();   // 0x000000014054DAF0
template<> bool entt::meta_any::allow_cast<Arg2_140673B20>();   // 0x00000001405355C0
template<> const Arg2_140673B20* entt::meta_any::try_cast<const Arg2_140673B20>();   // 0x000000014054DBD0
template<> bool entt::meta_any::allow_cast<Arg3_140673B20>();   // 0x00000001405356C0
template<> const Arg3_140673B20* entt::meta_any::try_cast<const Arg3_140673B20>();   // 0x000000014054DCB0
template<> bool entt::meta_any::allow_cast<Arg4_140673B20>();   // 0x00000001405357C0
template<> const Arg4_140673B20* entt::meta_any::try_cast<const Arg4_140673B20>();   // 0x000000014054DD90
Result_140673B20& sub_00000001406810A0(Arg1_140673B20*, Arg2_140673B20, Arg3_140673B20, Arg4_140673B20);   // 0x00000001406810A0

struct Type_140673B20;

// 0x0000000140673B20
entt::meta_any sub_0000000140673B20(entt::meta_handle instance, entt::meta_any* args)
{
    return entt::internal::invoke<Type_140673B20, &sub_00000001406810A0, entt::as_is_t>(std::move(instance), args, std::make_index_sequence<4>{});
}
