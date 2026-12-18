// Constructor of a class derived from the 0x14125B5B0 base: runs the base constructor, then installs its
// vtable (0x141F478A8). Non-original form: the vtable store is written out because the class's virtual functions
// are not known yet.

struct sub_000000014128A250_Base
{
    void* pVTable;                                   // +0x00

    sub_000000014128A250_Base();   // 0x000000014125B5B0
};

extern void* g_0000000141F478A8[];   // 0x0000000141F478A8

struct sub_000000014128A250_Object : sub_000000014128A250_Base
{
    sub_000000014128A250_Object();
};

// 0x000000014128A250
sub_000000014128A250_Object::sub_000000014128A250_Object()
{
    pVTable = g_0000000141F478A8;
}
