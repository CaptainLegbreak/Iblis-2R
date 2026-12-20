// A compiler-made scalar deleting destructor: the class over its polymorphic base, with a member whose
// destructor is out of line; the compiler makes both vtables and deleting destructors, which the judge
// compares with the image (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Member_140A7CCF0
{
    ~Member_140A7CCF0();   // 0x0000000140A7CCF0
};

struct Base_14176C5F0
{
    virtual ~Base_14176C5F0() {}
};

struct Object_1411D5F80 : Base_14176C5F0
{
    Member_140A7CCF0 tMember;   // 0x8
    Object_1411D5F80();
    ~Object_1411D5F80() override {}
};

// the constructor makes the compiler emit the vtables and deleting destructors (a helper: not compared)
Object_1411D5F80::Object_1411D5F80() {}

// 0x00000001411D5F80 thunk vdtor:Object_1411D5F80
