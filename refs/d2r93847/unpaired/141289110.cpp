// Constructor of a class derived from the 0x14125B560 base: runs the base constructor, then installs its
// vtable (0x141F478C8). Non-original form: the vtable store is written out because the class's virtual functions
// are not known yet.

struct sub_0000000141289110_Base
{
    void* pVTable;                                   // +0x00

    sub_0000000141289110_Base();   // 0x000000014125B560
};

extern void* g_0000000141F478C8[];   // 0x0000000141F478C8

struct sub_0000000141289110_Object : sub_0000000141289110_Base
{
    sub_0000000141289110_Object();
};

// 0x0000000141289110
sub_0000000141289110_Object::sub_0000000141289110_Object()
{
    pVTable = g_0000000141F478C8;
}
