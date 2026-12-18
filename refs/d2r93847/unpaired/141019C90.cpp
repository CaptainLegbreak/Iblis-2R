// Constructor of a class derived from the 0x141015E70 base: runs the base constructor, then installs its
// vtable (0x141E2C808). Non-original form: the vtable store is written out because the class's virtual functions
// are not known yet.

struct sub_0000000141019C90_Base
{
    void* pVTable;                                   // +0x00

    sub_0000000141019C90_Base();   // 0x0000000141015E70
};

extern void* g_0000000141E2C808[];   // 0x0000000141E2C808

struct sub_0000000141019C90_Object : sub_0000000141019C90_Base
{
    sub_0000000141019C90_Object();
};

// 0x0000000141019C90
sub_0000000141019C90_Object::sub_0000000141019C90_Object()
{
    pVTable = g_0000000141E2C808;
}
