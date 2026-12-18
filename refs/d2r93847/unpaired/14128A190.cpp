// Constructor of a class derived from the 0x14125B5B0 base: runs the base constructor, then installs its
// vtable (0x141EE65A8). Non-original form: the vtable store is written out because the class's virtual functions
// are not known yet.

struct sub_000000014128A190_Base
{
    void* pVTable;                                   // +0x00

    sub_000000014128A190_Base();   // 0x000000014125B5B0
};

extern void* g_0000000141EE65A8[];   // 0x0000000141EE65A8

struct sub_000000014128A190_Object : sub_000000014128A190_Base
{
    sub_000000014128A190_Object();
};

// 0x000000014128A190
sub_000000014128A190_Object::sub_000000014128A190_Object()
{
    pVTable = g_0000000141EE65A8;
}
