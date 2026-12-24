// EnTT 3.6 (MIT) internal::invoke for a function reflected with meta_factory::func: casts the arguments and calls it.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Arg1_1404E3190;
enum class Arg2_1404E3190 : int;
struct Arg3_1404E3190
{
    void* pValue;
};
struct Arg4_1404E3190
{
    unsigned long long value;
    Arg4_1404E3190(const Arg4_1404E3190& other) : value(other.value) {}
};
struct Result_1404E3190
{
    float value;
};

template<> const void* entt::any::basic_vtable<Result_1404E3190>(const operation, const any&, const void*);   // 0x0000000140558EC0
template<> entt::internal::meta_type_node* entt::internal::meta_node<Result_1404E3190>::resolve() noexcept;   // 0x000000014050A770
template<> bool entt::meta_any::allow_cast<Arg1_1404E3190*>();   // 0x00000001405354C0
template<> Arg1_1404E3190* const* entt::meta_any::try_cast<Arg1_1404E3190* const>();   // 0x000000014054DAF0
template<> bool entt::meta_any::allow_cast<Arg2_1404E3190>();   // 0x00000001405355C0
template<> const Arg2_1404E3190* entt::meta_any::try_cast<const Arg2_1404E3190>();   // 0x000000014054DBD0
template<> bool entt::meta_any::allow_cast<Arg3_1404E3190>();   // 0x00000001405356C0
template<> const Arg3_1404E3190* entt::meta_any::try_cast<const Arg3_1404E3190>();   // 0x000000014054DCB0
template<> bool entt::meta_any::allow_cast<Arg4_1404E3190>();   // 0x00000001405357C0
template<> const Arg4_1404E3190* entt::meta_any::try_cast<const Arg4_1404E3190>();   // 0x000000014054DD90
Result_1404E3190& sub_0000000140519140(Arg1_1404E3190*, Arg2_1404E3190, Arg3_1404E3190, Arg4_1404E3190);   // 0x0000000140519140

struct Type_1404E3190;

// 0x00000001404E3190
entt::meta_any sub_00000001404E3190(entt::meta_handle instance, entt::meta_any* args)
{
    return entt::internal::invoke<Type_1404E3190, &sub_0000000140519140, entt::as_is_t>(std::move(instance), args, std::make_index_sequence<4>{});
}
