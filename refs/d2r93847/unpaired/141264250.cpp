// Constructor of a class derived from the 0x14125B5B0 base: runs the base constructor, then installs its
// vtable (0x141EA4F18). Non-original form: the vtable store is written out because the class's virtual functions
// are not known yet.

struct sub_0000000141264250_Base
{
    void* pVTable;                                   // +0x00

    sub_0000000141264250_Base();   // 0x000000014125B5B0
};

extern void* g_0000000141EA4F18[];   // 0x0000000141EA4F18

struct sub_0000000141264250_Object : sub_0000000141264250_Base
{
    sub_0000000141264250_Object();
};

// 0x0000000141264250
sub_0000000141264250_Object::sub_0000000141264250_Object()
{
    pVTable = g_0000000141EA4F18;
}
