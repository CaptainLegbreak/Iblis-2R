// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_14148DB60
{
    Object_14148DB60();
    virtual ~Object_14148DB60();   // 0x000000014148DBC0
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_14148DB60::Object_14148DB60() {}

// 0x000000014148DB60 thunk vdtor:Object_14148DB60
