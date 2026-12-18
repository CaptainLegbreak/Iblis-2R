// Constructor of a class derived from the 0x14111A1D0 base: runs the base constructor, then installs its
// vtable (0x141E6E4A0). Non-original form: the vtable store is written out because the class's virtual functions
// are not known yet.

struct sub_00000001411411E0_Base
{
    void* pVTable;                                   // +0x00

    sub_00000001411411E0_Base();   // 0x000000014111A1D0
};

extern void* g_0000000141E6E4A0[];   // 0x0000000141E6E4A0

struct sub_00000001411411E0_Object : sub_00000001411411E0_Base
{
    sub_00000001411411E0_Object();
};

// 0x00000001411411E0
sub_00000001411411E0_Object::sub_00000001411411E0_Object()
{
    pVTable = g_0000000141E6E4A0;
}
