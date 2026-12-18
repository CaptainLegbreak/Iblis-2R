// Constructor of a class derived from the 0x14125B5B0 base: runs the base constructor, then installs its
// vtable (0x141F475C0). Non-original form: the vtable store is written out because the class's virtual functions
// are not known yet.

struct sub_0000000141285340_Base
{
    void* pVTable;                                   // +0x00

    sub_0000000141285340_Base();   // 0x000000014125B5B0
};

extern void* g_0000000141F475C0[];   // 0x0000000141F475C0

struct sub_0000000141285340_Object : sub_0000000141285340_Base
{
    sub_0000000141285340_Object();
};

// 0x0000000141285340
sub_0000000141285340_Object::sub_0000000141285340_Object()
{
    pVTable = g_0000000141F475C0;
}
