// EnTT 3.6 (MIT) internal::invoke for a function reflected with meta_factory::func: casts the arguments and calls it.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Arg1_140673370;
enum class Arg2_140673370 : int;
struct Arg3_140673370
{
    void* pValue;
};
struct Arg4_140673370
{
    unsigned long long value;
    Arg4_140673370(const Arg4_140673370& other) : value(other.value) {}
};
enum class Result_140673370 : unsigned long long;

template<> const void* entt::any::basic_vtable<Result_140673370>(const operation, const any&, const void*);   // 0x000000014068D680
template<> entt::internal::meta_type_node* entt::internal::meta_node<Result_140673370>::resolve() noexcept;   // 0x00000001406776E0
template<> bool entt::meta_any::allow_cast<Arg1_140673370*>();   // 0x00000001405354C0
template<> Arg1_140673370* const* entt::meta_any::try_cast<Arg1_140673370* const>();   // 0x000000014054DAF0
template<> bool entt::meta_any::allow_cast<Arg2_140673370>();   // 0x00000001405355C0
template<> const Arg2_140673370* entt::meta_any::try_cast<const Arg2_140673370>();   // 0x000000014054DBD0
template<> bool entt::meta_any::allow_cast<Arg3_140673370>();   // 0x00000001405356C0
template<> const Arg3_140673370* entt::meta_any::try_cast<const Arg3_140673370>();   // 0x000000014054DCB0
template<> bool entt::meta_any::allow_cast<Arg4_140673370>();   // 0x00000001405357C0
template<> const Arg4_140673370* entt::meta_any::try_cast<const Arg4_140673370>();   // 0x000000014054DD90
Result_140673370& sub_000000014067F590(Arg1_140673370*, Arg2_140673370, Arg3_140673370, Arg4_140673370);   // 0x000000014067F590

struct Type_140673370;

// 0x0000000140673370
entt::meta_any sub_0000000140673370(entt::meta_handle instance, entt::meta_any* args)
{
    return entt::internal::invoke<Type_140673370, &sub_000000014067F590, entt::as_is_t>(std::move(instance), args, std::make_index_sequence<4>{});
}
