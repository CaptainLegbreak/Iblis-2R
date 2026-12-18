// Constructor of a class derived from the 0x14125B490 base: runs the base constructor, then installs its
// vtable (0x141EE5748). Non-original form: the vtable store is written out because the class's virtual functions
// are not known yet.

struct sub_0000000141264380_Base
{
    void* pVTable;                                   // +0x00

    sub_0000000141264380_Base();   // 0x000000014125B490
};

extern void* g_0000000141EE5748[];   // 0x0000000141EE5748

struct sub_0000000141264380_Object : sub_0000000141264380_Base
{
    sub_0000000141264380_Object();
};

// 0x0000000141264380
sub_0000000141264380_Object::sub_0000000141264380_Object()
{
    pVTable = g_0000000141EE5748;
}
