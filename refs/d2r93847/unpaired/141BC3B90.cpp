// Constructor of a class derived from the 0x141BB92F0 base: runs the base constructor, then installs its
// vtable (0x1420CC850). Non-original form: the vtable store is written out because the class's virtual functions
// are not known yet.

struct sub_0000000141BC3B90_Base
{
    void* pVTable;                                   // +0x00

    sub_0000000141BC3B90_Base();   // 0x0000000141BB92F0
};

extern void* g_00000001420CC850[];   // 0x00000001420CC850

struct sub_0000000141BC3B90_Object : sub_0000000141BC3B90_Base
{
    sub_0000000141BC3B90_Object();
};

// 0x0000000141BC3B90
sub_0000000141BC3B90_Object::sub_0000000141BC3B90_Object()
{
    pVTable = g_00000001420CC850;
}
