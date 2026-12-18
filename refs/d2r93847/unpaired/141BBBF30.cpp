// Constructor of a class derived from the 0x141BBC1F0 base: runs the base constructor, then installs its
// vtable (0x1420CC850). Non-original form: the vtable store is written out because the class's virtual functions
// are not known yet.

struct sub_0000000141BBBF30_Base
{
    void* pVTable;                                   // +0x00

    sub_0000000141BBBF30_Base();   // 0x0000000141BBC1F0
};

extern void* g_00000001420CC850[];   // 0x00000001420CC850

struct sub_0000000141BBBF30_Object : sub_0000000141BBBF30_Base
{
    sub_0000000141BBBF30_Object();
};

// 0x0000000141BBBF30
sub_0000000141BBBF30_Object::sub_0000000141BBBF30_Object()
{
    pVTable = g_00000001420CC850;
}
