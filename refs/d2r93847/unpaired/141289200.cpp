// Constructor of a class derived from the 0x14125B5B0 base: runs the base constructor, then installs its
// vtable (0x141F478E8). Non-original form: the vtable store is written out because the class's virtual functions
// are not known yet.

struct sub_0000000141289200_Base
{
    void* pVTable;                                   // +0x00

    sub_0000000141289200_Base();   // 0x000000014125B5B0
};

extern void* g_0000000141F478E8[];   // 0x0000000141F478E8

struct sub_0000000141289200_Object : sub_0000000141289200_Base
{
    sub_0000000141289200_Object();
};

// 0x0000000141289200
sub_0000000141289200_Object::sub_0000000141289200_Object()
{
    pVTable = g_0000000141F478E8;
}
