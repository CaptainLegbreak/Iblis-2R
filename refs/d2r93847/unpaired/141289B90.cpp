// Constructor of a class derived from the 0x14125B560 base: runs the base constructor, then installs its
// vtable (0x141F480C8). Non-original form: the vtable store is written out because the class's virtual functions
// are not known yet.

struct sub_0000000141289B90_Base
{
    void* pVTable;                                   // +0x00

    sub_0000000141289B90_Base();   // 0x000000014125B560
};

extern void* g_0000000141F480C8[];   // 0x0000000141F480C8

struct sub_0000000141289B90_Object : sub_0000000141289B90_Base
{
    sub_0000000141289B90_Object();
};

// 0x0000000141289B90
sub_0000000141289B90_Object::sub_0000000141289B90_Object()
{
    pVTable = g_0000000141F480C8;
}
