// EnTT 3.6 (MIT) internal::invoke for a function reflected with meta_factory::func: casts the arguments and calls it.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Arg1_14086B8B0;
enum class Arg2_14086B8B0 : int;
struct Arg3_14086B8B0
{
    void* pValue;
};
struct Arg4_14086B8B0
{
    unsigned long long value;
    Arg4_14086B8B0(const Arg4_14086B8B0& other) : value(other.value) {}
};
enum class Result_14086B8B0 : unsigned char;

template<> const void* entt::any::basic_vtable<Result_14086B8B0>(const operation, const any&, const void*);   // 0x00000001408C72A0
template<> entt::internal::meta_type_node* entt::internal::meta_node<Result_14086B8B0>::resolve() noexcept;   // 0x000000014088A1C0
template<> bool entt::meta_any::allow_cast<Arg1_14086B8B0*>();   // 0x00000001405A3DF0
template<> Arg1_14086B8B0* const* entt::meta_any::try_cast<Arg1_14086B8B0* const>();   // 0x00000001405BC5C0
template<> bool entt::meta_any::allow_cast<Arg2_14086B8B0>();   // 0x00000001405A3EF0
template<> const Arg2_14086B8B0* entt::meta_any::try_cast<const Arg2_14086B8B0>();   // 0x00000001405BC6A0
template<> bool entt::meta_any::allow_cast<Arg3_14086B8B0>();   // 0x00000001405A3FF0
template<> const Arg3_14086B8B0* entt::meta_any::try_cast<const Arg3_14086B8B0>();   // 0x00000001405BC780
template<> bool entt::meta_any::allow_cast<Arg4_14086B8B0>();   // 0x00000001405A40F0
template<> const Arg4_14086B8B0* entt::meta_any::try_cast<const Arg4_14086B8B0>();   // 0x00000001405BC860
Result_14086B8B0& sub_0000000140890920(Arg1_14086B8B0*, Arg2_14086B8B0, Arg3_14086B8B0, Arg4_14086B8B0);   // 0x0000000140890920

struct Type_14086B8B0;

// 0x000000014086B8B0
entt::meta_any sub_000000014086B8B0(entt::meta_handle instance, entt::meta_any* args)
{
    return entt::internal::invoke<Type_14086B8B0, &sub_0000000140890920, entt::as_is_t>(std::move(instance), args, std::make_index_sequence<4>{});
}
