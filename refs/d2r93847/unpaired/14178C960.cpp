// Constructor of a class derived from the 0x1417BA590 base: runs the base constructor, then installs its
// vtable (0x14201D1C8). Non-original form: the vtable store is written out because the class's virtual functions
// are not known yet.

struct sub_000000014178C960_Base
{
    void* pVTable;                                   // +0x00

    sub_000000014178C960_Base();   // 0x00000001417BA590
};

extern void* g_000000014201D1C8[];   // 0x000000014201D1C8

struct sub_000000014178C960_Object : sub_000000014178C960_Base
{
    sub_000000014178C960_Object();
};

// 0x000000014178C960
sub_000000014178C960_Object::sub_000000014178C960_Object()
{
    pVTable = g_000000014201D1C8;
}
