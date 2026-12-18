// Constructor of a class derived from the 0x14125B490 base: runs the base constructor, then installs its
// vtable (0x141F475A0). Non-original form: the vtable store is written out because the class's virtual functions
// are not known yet.

struct sub_0000000141285480_Base
{
    void* pVTable;                                   // +0x00

    sub_0000000141285480_Base();   // 0x000000014125B490
};

extern void* g_0000000141F475A0[];   // 0x0000000141F475A0

struct sub_0000000141285480_Object : sub_0000000141285480_Base
{
    sub_0000000141285480_Object();
};

// 0x0000000141285480
sub_0000000141285480_Object::sub_0000000141285480_Object()
{
    pVTable = g_0000000141F475A0;
}
