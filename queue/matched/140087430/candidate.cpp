// EnTT 3.6 (MIT) any::basic_vtable<void>: the operations of an empty any, which do nothing. The linker folded every other function
// that only returns 0 into this one.
// iblis: std:c++17
#include "entt/entt.hpp"

// 0x0000000140087430
const void* entt::any::void_vtable(const operation, const any&, const void*)
{
    return nullptr;
}
