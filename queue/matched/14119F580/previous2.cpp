// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_14119F580
{
    Object_14119F580();
    virtual ~Object_14119F580();   // 0x000000014119F5E0
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_14119F580::Object_14119F580() {}

// 0x000000014119F580 thunk vdtor:Object_14119F580
