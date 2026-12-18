// Constructor of a class derived from the 0x14125B5B0 base: runs the base constructor, then installs its
// vtable (0x141F47E28). Non-original form: the vtable store is written out because the class's virtual functions
// are not known yet.

struct sub_0000000141289080_Base
{
    void* pVTable;                                   // +0x00

    sub_0000000141289080_Base();   // 0x000000014125B5B0
};

extern void* g_0000000141F47E28[];   // 0x0000000141F47E28

struct sub_0000000141289080_Object : sub_0000000141289080_Base
{
    sub_0000000141289080_Object();
};

// 0x0000000141289080
sub_0000000141289080_Object::sub_0000000141289080_Object()
{
    pVTable = g_0000000141F47E28;
}
