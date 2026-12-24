// EnTT 3.6 (MIT) internal::invoke for a function reflected with meta_factory::func: casts the arguments and calls it.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Arg1_1407B6510;
enum class Arg2_1407B6510 : int;
struct Arg3_1407B6510
{
    void* pValue;
};
struct Arg4_1407B6510
{
    unsigned long long value;
    Arg4_1407B6510(const Arg4_1407B6510& other) : value(other.value) {}
};
enum class Result_1407B6510 : unsigned short;

template<> const void* entt::any::basic_vtable<Result_1407B6510>(const operation, const any&, const void*);   // 0x00000001407CA2A0
template<> entt::internal::meta_type_node* entt::internal::meta_node<Result_1407B6510>::resolve() noexcept;   // 0x00000001407BC270
template<> bool entt::meta_any::allow_cast<Arg1_1407B6510*>();   // 0x00000001405354C0
template<> Arg1_1407B6510* const* entt::meta_any::try_cast<Arg1_1407B6510* const>();   // 0x000000014054DAF0
template<> bool entt::meta_any::allow_cast<Arg2_1407B6510>();   // 0x00000001405355C0
template<> const Arg2_1407B6510* entt::meta_any::try_cast<const Arg2_1407B6510>();   // 0x000000014054DBD0
template<> bool entt::meta_any::allow_cast<Arg3_1407B6510>();   // 0x00000001405356C0
template<> const Arg3_1407B6510* entt::meta_any::try_cast<const Arg3_1407B6510>();   // 0x000000014054DCB0
template<> bool entt::meta_any::allow_cast<Arg4_1407B6510>();   // 0x00000001405357C0
template<> const Arg4_1407B6510* entt::meta_any::try_cast<const Arg4_1407B6510>();   // 0x000000014054DD90
Result_1407B6510& sub_00000001407BCD00(Arg1_1407B6510*, Arg2_1407B6510, Arg3_1407B6510, Arg4_1407B6510);   // 0x00000001407BCD00

struct Type_1407B6510;

// 0x00000001407B6510
entt::meta_any sub_00000001407B6510(entt::meta_handle instance, entt::meta_any* args)
{
    return entt::internal::invoke<Type_1407B6510, &sub_00000001407BCD00, entt::as_is_t>(std::move(instance), args, std::make_index_sequence<4>{});
}
