// EnTT 3.6 (MIT) internal::setter for a one-byte enum data member: casts the value and stores it in the instance.
// iblis: std:c++17
#include "entt/entt.hpp"

enum class Result_14086B8B0 : unsigned char;
struct Type_140890450
{
    Result_14086B8B0 tValue;                   // 0x00
};

template<> entt::internal::meta_type_node* entt::internal::meta_node<Type_140890450>::resolve() noexcept;   // 0x000000014088A1C0
// iblis: differs the linker folded this resolve with the enum's, which has the same code
template<> entt::id_type entt::type_seq<Type_140890450>::value() noexcept;   // 0x00000001405D0BC0
template<> bool entt::meta_any::allow_cast<Result_14086B8B0>();   // 0x0000000140639EB0
template<> const Result_14086B8B0* entt::meta_any::try_cast<const Result_14086B8B0>();   // 0x000000014063CA50

// 0x0000000140890450
template bool entt::internal::setter<Type_140890450, &Type_140890450::tValue>(entt::meta_handle, entt::meta_any);
