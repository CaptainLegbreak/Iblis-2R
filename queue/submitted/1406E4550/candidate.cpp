// EnTT 3.6 (MIT) internal::invoke for a function reflected with meta_factory::func: casts the arguments and calls it.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Arg1_1406E4550;
enum class Arg2_1406E4550 : int;
struct Arg3_1406E4550
{
    void* pValue;
};
struct Arg4_1406E4550
{
    unsigned long long value;
    Arg4_1406E4550(const Arg4_1406E4550& other) : value(other.value) {}
};
enum class Result_1406E4550 : unsigned long long;

template<> const void* entt::any::basic_vtable<Result_1406E4550>(const operation, const any&, const void*);   // 0x00000001406FDFF0
template<> entt::internal::meta_type_node* entt::internal::meta_node<Result_1406E4550>::resolve() noexcept;   // 0x00000001406E6650
template<> bool entt::meta_any::allow_cast<Arg1_1406E4550*>();   // 0x00000001405A3DF0
template<> Arg1_1406E4550* const* entt::meta_any::try_cast<Arg1_1406E4550* const>();   // 0x00000001405BC5C0
template<> bool entt::meta_any::allow_cast<Arg2_1406E4550>();   // 0x00000001405A3EF0
template<> const Arg2_1406E4550* entt::meta_any::try_cast<const Arg2_1406E4550>();   // 0x00000001405BC6A0
template<> bool entt::meta_any::allow_cast<Arg3_1406E4550>();   // 0x00000001405A3FF0
template<> const Arg3_1406E4550* entt::meta_any::try_cast<const Arg3_1406E4550>();   // 0x00000001405BC780
template<> bool entt::meta_any::allow_cast<Arg4_1406E4550>();   // 0x00000001405A40F0
template<> const Arg4_1406E4550* entt::meta_any::try_cast<const Arg4_1406E4550>();   // 0x00000001405BC860
Result_1406E4550& sub_00000001406F4480(Arg1_1406E4550*, Arg2_1406E4550, Arg3_1406E4550, Arg4_1406E4550);   // 0x00000001406F4480

struct Type_1406E4550;

// 0x00000001406E4550
entt::meta_any sub_00000001406E4550(entt::meta_handle instance, entt::meta_any* args)
{
    return entt::internal::invoke<Type_1406E4550, &sub_00000001406F4480, entt::as_is_t>(std::move(instance), args, std::make_index_sequence<4>{});
}
