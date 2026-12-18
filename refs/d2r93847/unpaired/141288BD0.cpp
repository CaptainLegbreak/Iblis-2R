// Constructor of a class derived from the 0x14125B560 base: runs the base constructor, then installs its
// vtable (0x141F47988). Non-original form: the vtable store is written out because the class's virtual functions
// are not known yet.

struct sub_0000000141288BD0_Base
{
    void* pVTable;                                   // +0x00

    sub_0000000141288BD0_Base();   // 0x000000014125B560
};

extern void* g_0000000141F47988[];   // 0x0000000141F47988

struct sub_0000000141288BD0_Object : sub_0000000141288BD0_Base
{
    sub_0000000141288BD0_Object();
};

// 0x0000000141288BD0
sub_0000000141288BD0_Object::sub_0000000141288BD0_Object()
{
    pVTable = g_0000000141F47988;
}
