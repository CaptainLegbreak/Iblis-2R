// Constructor of a class derived from the 0x14125B5B0 base: runs the base constructor, then installs its
// vtable (0x141F47E68). Non-original form: the vtable store is written out because the class's virtual functions
// are not known yet.

struct sub_0000000141289320_Base
{
    void* pVTable;                                   // +0x00

    sub_0000000141289320_Base();   // 0x000000014125B5B0
};

extern void* g_0000000141F47E68[];   // 0x0000000141F47E68

struct sub_0000000141289320_Object : sub_0000000141289320_Base
{
    sub_0000000141289320_Object();
};

// 0x0000000141289320
sub_0000000141289320_Object::sub_0000000141289320_Object()
{
    pVTable = g_0000000141F47E68;
}
