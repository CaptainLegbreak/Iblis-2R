// Constructor of a class derived from the 0x14125B5B0 base: runs the base constructor, then installs its
// vtable (0x141F47F88). Non-original form: the vtable store is written out because the class's virtual functions
// are not known yet.

struct sub_0000000141288960_Base
{
    void* pVTable;                                   // +0x00

    sub_0000000141288960_Base();   // 0x000000014125B5B0
};

extern void* g_0000000141F47F88[];   // 0x0000000141F47F88

struct sub_0000000141288960_Object : sub_0000000141288960_Base
{
    sub_0000000141288960_Object();
};

// 0x0000000141288960
sub_0000000141288960_Object::sub_0000000141288960_Object()
{
    pVTable = g_0000000141F47F88;
}
