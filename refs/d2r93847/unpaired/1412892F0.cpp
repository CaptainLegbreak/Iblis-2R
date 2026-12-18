// Constructor of a class derived from the 0x14125B560 base: runs the base constructor, then installs its
// vtable (0x141F47E68). Non-original form: the vtable store is written out because the class's virtual functions
// are not known yet.

struct sub_00000001412892F0_Base
{
    void* pVTable;                                   // +0x00

    sub_00000001412892F0_Base();   // 0x000000014125B560
};

extern void* g_0000000141F47E68[];   // 0x0000000141F47E68

struct sub_00000001412892F0_Object : sub_00000001412892F0_Base
{
    sub_00000001412892F0_Object();
};

// 0x00000001412892F0
sub_00000001412892F0_Object::sub_00000001412892F0_Object()
{
    pVTable = g_0000000141F47E68;
}
