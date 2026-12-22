// Ported by tools/clone_port.py from the verified 0x00000001406E4740 (sub_00000001406E4740): the same code once relocations are masked.
// EnTT 3.6 (MIT) internal::invoke for a function reflected with meta_factory::func: casts the arguments and calls it.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Arg1_1406E4740;
enum class Arg2_1406E4740 : int;
struct Arg3_1406E4740
{
    void* pValue;
};
struct Arg4_1406E4740
{
    unsigned long long value;
    Arg4_1406E4740(const Arg4_1406E4740& other) : value(other.value) {}
};
struct Result_1406E4740
{
    float aValue[3];
};

template<> const void* entt::any::basic_vtable<Result_1406E4740>(const operation, const any&, const void*);   // 0x00000001406FDF00
template<> entt::internal::meta_type_node* entt::internal::meta_node<Result_1406E4740>::resolve() noexcept;   // 0x00000001406E6760
template<> bool entt::meta_any::allow_cast<Arg1_1406E4740*>();   // 0x00000001405A3DF0
template<> Arg1_1406E4740* const* entt::meta_any::try_cast<Arg1_1406E4740* const>();   // 0x00000001405BC5C0
template<> bool entt::meta_any::allow_cast<Arg2_1406E4740>();   // 0x00000001405A3EF0
template<> const Arg2_1406E4740* entt::meta_any::try_cast<const Arg2_1406E4740>();   // 0x00000001405BC6A0
template<> bool entt::meta_any::allow_cast<Arg3_1406E4740>();   // 0x00000001405A3FF0
template<> const Arg3_1406E4740* entt::meta_any::try_cast<const Arg3_1406E4740>();   // 0x00000001405BC780
template<> bool entt::meta_any::allow_cast<Arg4_1406E4740>();   // 0x00000001405A40F0
template<> const Arg4_1406E4740* entt::meta_any::try_cast<const Arg4_1406E4740>();   // 0x00000001405BC860
Result_1406E4740& sub_00000001406F3E50(Arg1_1406E4740*, Arg2_1406E4740, Arg3_1406E4740, Arg4_1406E4740);   // 0x00000001406F3E50

struct Type_1406E4740;

// 0x00000001406E4360
entt::meta_any sub_00000001406E4360(entt::meta_handle instance, entt::meta_any* args)
{
    return entt::internal::invoke<Type_1406E4740, &sub_00000001406F3E50, entt::as_is_t>(std::move(instance), args, std::make_index_sequence<4>{});
}
