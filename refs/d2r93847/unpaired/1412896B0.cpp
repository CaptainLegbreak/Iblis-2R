// Constructor of a class derived from the 0x14125B560 base: runs the base constructor, then installs its
// vtable (0x141F47D28). Non-original form: the vtable store is written out because the class's virtual functions
// are not known yet.

struct sub_00000001412896B0_Base
{
    void* pVTable;                                   // +0x00

    sub_00000001412896B0_Base();   // 0x000000014125B560
};

extern void* g_0000000141F47D28[];   // 0x0000000141F47D28

struct sub_00000001412896B0_Object : sub_00000001412896B0_Base
{
    sub_00000001412896B0_Object();
};

// 0x00000001412896B0
sub_00000001412896B0_Object::sub_00000001412896B0_Object()
{
    pVTable = g_0000000141F47D28;
}
