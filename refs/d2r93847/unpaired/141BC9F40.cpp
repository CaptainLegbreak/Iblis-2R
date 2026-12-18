// Constructor of a class derived from the 0x141BBC1F0 base: runs the base constructor, then installs its
// vtable (0x1420CCC78). Non-original form: the vtable store is written out because the class's virtual functions
// are not known yet.

struct sub_0000000141BC9F40_Base
{
    void* pVTable;                                   // +0x00

    sub_0000000141BC9F40_Base();   // 0x0000000141BBC1F0
};

extern void* g_00000001420CCC78[];   // 0x00000001420CCC78

struct sub_0000000141BC9F40_Object : sub_0000000141BC9F40_Base
{
    sub_0000000141BC9F40_Object();
};

// 0x0000000141BC9F40
sub_0000000141BC9F40_Object::sub_0000000141BC9F40_Object()
{
    pVTable = g_00000001420CCC78;
}
