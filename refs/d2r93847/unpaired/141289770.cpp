// Constructor of a class derived from the 0x14125B560 base: runs the base constructor, then installs its
// vtable (0x141F47888). Non-original form: the vtable store is written out because the class's virtual functions
// are not known yet.

struct sub_0000000141289770_Base
{
    void* pVTable;                                   // +0x00

    sub_0000000141289770_Base();   // 0x000000014125B560
};

extern void* g_0000000141F47888[];   // 0x0000000141F47888

struct sub_0000000141289770_Object : sub_0000000141289770_Base
{
    sub_0000000141289770_Object();
};

// 0x0000000141289770
sub_0000000141289770_Object::sub_0000000141289770_Object()
{
    pVTable = g_0000000141F47888;
}
