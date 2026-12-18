// Constructor of a class derived from the 0x14125B5B0 base: runs the base constructor, then installs its
// vtable (0x141F47E88). Non-original form: the vtable store is written out because the class's virtual functions
// are not known yet.

struct sub_0000000141289C80_Base
{
    void* pVTable;                                   // +0x00

    sub_0000000141289C80_Base();   // 0x000000014125B5B0
};

extern void* g_0000000141F47E88[];   // 0x0000000141F47E88

struct sub_0000000141289C80_Object : sub_0000000141289C80_Base
{
    sub_0000000141289C80_Object();
};

// 0x0000000141289C80
sub_0000000141289C80_Object::sub_0000000141289C80_Object()
{
    pVTable = g_0000000141F47E88;
}
