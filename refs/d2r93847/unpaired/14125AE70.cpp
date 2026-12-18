// Constructor of a class derived from the 0x14125B490 base: runs the base constructor, then installs its
// vtable (0x141EA4F18). Non-original form: the vtable store is written out because the class's virtual functions
// are not known yet.

struct sub_000000014125AE70_Base
{
    void* pVTable;                                   // +0x00

    sub_000000014125AE70_Base();   // 0x000000014125B490
};

extern void* g_0000000141EA4F18[];   // 0x0000000141EA4F18

struct sub_000000014125AE70_Object : sub_000000014125AE70_Base
{
    sub_000000014125AE70_Object();
};

// 0x000000014125AE70
sub_000000014125AE70_Object::sub_000000014125AE70_Object()
{
    pVTable = g_0000000141EA4F18;
}
