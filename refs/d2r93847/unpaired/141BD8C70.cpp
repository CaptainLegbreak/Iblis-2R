// Constructor of a class derived from the 0x141BBBF30 base: runs the base constructor, then installs its
// vtable (0x1420CC850). Non-original form: the vtable store is written out because the class's virtual functions
// are not known yet.

struct sub_0000000141BD8C70_Base
{
    void* pVTable;                                   // +0x00

    sub_0000000141BD8C70_Base();   // 0x0000000141BBBF30
};

extern void* g_00000001420CC850[];   // 0x00000001420CC850

struct sub_0000000141BD8C70_Object : sub_0000000141BD8C70_Base
{
    sub_0000000141BD8C70_Object();
};

// 0x0000000141BD8C70
sub_0000000141BD8C70_Object::sub_0000000141BD8C70_Object()
{
    pVTable = g_00000001420CC850;
}
