// Constructor of a class derived from the 0x14125B560 base: runs the base constructor, then installs its
// vtable (0x141F47B68). Non-original form: the vtable store is written out because the class's virtual functions
// are not known yet.

struct sub_000000014128A340_Base
{
    void* pVTable;                                   // +0x00

    sub_000000014128A340_Base();   // 0x000000014125B560
};

extern void* g_0000000141F47B68[];   // 0x0000000141F47B68

struct sub_000000014128A340_Object : sub_000000014128A340_Base
{
    sub_000000014128A340_Object();
};

// 0x000000014128A340
sub_000000014128A340_Object::sub_000000014128A340_Object()
{
    pVTable = g_0000000141F47B68;
}
