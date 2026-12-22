// EnTT 3.6 (MIT) internal::invoke for a function reflected with meta_factory::func: casts the arguments and calls it.
// iblis: std:c++17
#include "entt/entt.hpp"
#include "D2R/Allocator.h"
struct Arg1_1406EC050;
enum class Arg2_1406EC050 : int;
struct Arg3_1406EC050
{
    void* pValue;
};
struct Arg4_1406EC050
{
    unsigned long long value;
    Arg4_1406EC050(const Arg4_1406EC050& other) : value(other.value) {}
};
struct Result_1406EC050
{
    unsigned long long aValues[5];

    static void* operator new(size_t nSize)
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};
template<> const void* entt::any::basic_vtable<Result_1406EC050>(const operation, const any&, const void*);   // 0x00000001406FCE40
template<> entt::internal::meta_type_node* entt::internal::meta_node<Result_1406EC050>::resolve() noexcept;   // 0x00000001406E7860
template<> bool entt::meta_any::allow_cast<Arg1_1406EC050*>();   // 0x00000001405A3DF0
template<> Arg1_1406EC050* const* entt::meta_any::try_cast<Arg1_1406EC050* const>();   // 0x00000001405BC5C0
template<> bool entt::meta_any::allow_cast<Arg2_1406EC050>();   // 0x00000001405A3EF0
template<> const Arg2_1406EC050* entt::meta_any::try_cast<const Arg2_1406EC050>();   // 0x00000001405BC6A0
template<> bool entt::meta_any::allow_cast<Arg3_1406EC050>();   // 0x00000001405A3FF0
template<> const Arg3_1406EC050* entt::meta_any::try_cast<const Arg3_1406EC050>();   // 0x00000001405BC780
template<> bool entt::meta_any::allow_cast<Arg4_1406EC050>();   // 0x00000001405A40F0
template<> const Arg4_1406EC050* entt::meta_any::try_cast<const Arg4_1406EC050>();   // 0x00000001405BC860
Result_1406EC050& sub_00000001406EBE80(Arg1_1406EC050*, Arg2_1406EC050, Arg3_1406EC050, Arg4_1406EC050);   // 0x00000001406EBE80
struct Type_1406EC050;
// 0x00000001406EC050
entt::meta_any sub_00000001406EC050(entt::meta_handle instance, entt::meta_any* args)
{
    auto dispatch = [](auto&&... params) { return entt::meta_any{sub_00000001406EBE80(std::forward<decltype(params)>(params)...)}; };
    if (args[0].allow_cast<Arg1_1406EC050*>() && args[1].allow_cast<Arg2_1406EC050>() && args[2].allow_cast<Arg3_1406EC050>() && args[3].allow_cast<Arg4_1406EC050>())
        return dispatch(args[0].cast<Arg1_1406EC050*>(), args[1].cast<Arg2_1406EC050>(), args[2].cast<Arg3_1406EC050>(), args[3].cast<Arg4_1406EC050>());
    return entt::meta_any{};
}
