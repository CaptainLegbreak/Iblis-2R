// EnTT 3.6 (MIT) internal::invoke for a function reflected with meta_factory::func: casts the arguments and calls it.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Arg1_140551A40;
enum class Arg2_140551A40 : int;
struct Arg3_140551A40
{
    void* pValue;
};
struct Arg4_140551A40
{
    unsigned long long value;
    Arg4_140551A40(const Arg4_140551A40& other) : value(other.value) {}
};
struct Result_140551A40
{
    float value;
};

template<> const void* entt::any::basic_vtable<Result_140551A40>(const operation, const any&, const void*);   // 0x00000001405C7A70
template<> entt::internal::meta_type_node* entt::internal::meta_node<Result_140551A40>::resolve() noexcept;   // 0x0000000140579180
template<> bool entt::meta_any::allow_cast<Arg1_140551A40*>();   // 0x00000001405A3DF0
template<> Arg1_140551A40* const* entt::meta_any::try_cast<Arg1_140551A40* const>();   // 0x00000001405BC5C0
template<> bool entt::meta_any::allow_cast<Arg2_140551A40>();   // 0x00000001405A3EF0
template<> const Arg2_140551A40* entt::meta_any::try_cast<const Arg2_140551A40>();   // 0x00000001405BC6A0
template<> bool entt::meta_any::allow_cast<Arg3_140551A40>();   // 0x00000001405A3FF0
template<> const Arg3_140551A40* entt::meta_any::try_cast<const Arg3_140551A40>();   // 0x00000001405BC780
template<> bool entt::meta_any::allow_cast<Arg4_140551A40>();   // 0x00000001405A40F0
template<> const Arg4_140551A40* entt::meta_any::try_cast<const Arg4_140551A40>();   // 0x00000001405BC860
Result_140551A40& sub_0000000140587B50(Arg1_140551A40*, Arg2_140551A40, Arg3_140551A40, Arg4_140551A40);   // 0x0000000140587B50

struct Type_140551A40;

// 0x0000000140551A40
entt::meta_any sub_0000000140551A40(entt::meta_handle instance, entt::meta_any* args)
{
    return entt::internal::invoke<Type_140551A40, &sub_0000000140587B50, entt::as_is_t>(std::move(instance), args, std::make_index_sequence<4>{});
}
