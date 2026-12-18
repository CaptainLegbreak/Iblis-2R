// Constructor of a class derived from the 0x14125B490 base: runs the base constructor, then installs its
// vtable (0x141E323C8). Non-original form: the vtable store is written out because the class's virtual functions
// are not known yet.

struct sub_00000001412643E0_Base
{
    void* pVTable;                                   // +0x00

    sub_00000001412643E0_Base();   // 0x000000014125B490
};

extern void* g_0000000141E323C8[];   // 0x0000000141E323C8

struct sub_00000001412643E0_Object : sub_00000001412643E0_Base
{
    sub_00000001412643E0_Object();
};

// 0x00000001412643E0
sub_00000001412643E0_Object::sub_00000001412643E0_Object()
{
    pVTable = g_0000000141E323C8;
}
