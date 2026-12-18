// Constructor of a class derived from the 0x14125B5B0 base: runs the base constructor, then installs its
// vtable (0x141F48148). Non-original form: the vtable store is written out because the class's virtual functions
// are not known yet.

struct sub_0000000141288A20_Base
{
    void* pVTable;                                   // +0x00

    sub_0000000141288A20_Base();   // 0x000000014125B5B0
};

extern void* g_0000000141F48148[];   // 0x0000000141F48148

struct sub_0000000141288A20_Object : sub_0000000141288A20_Base
{
    sub_0000000141288A20_Object();
};

// 0x0000000141288A20
sub_0000000141288A20_Object::sub_0000000141288A20_Object()
{
    pVTable = g_0000000141F48148;
}
