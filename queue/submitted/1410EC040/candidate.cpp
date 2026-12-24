// A compiler-made scalar deleting destructor of a class whose own destructor does nothing but its base's: the base's
// vtable is the one it leaves behind. The constructor makes the compiler emit both classes' vtables.
#include "D2R/Allocator.h"

struct Base_1410EC040
{
    virtual ~Base_1410EC040() {}   // 0x00000001410EB7E0
};
struct Object_1410EC040 : Base_1410EC040
{
    Object_1410EC040();
    virtual ~Object_1410EC040() {}
};

Object_1410EC040::Object_1410EC040() {}

// 0x00000001410EC040 thunk vdtor:Object_1410EC040
