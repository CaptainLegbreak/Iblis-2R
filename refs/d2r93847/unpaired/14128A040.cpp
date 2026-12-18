// Constructor of a class derived from the 0x14125B5B0 base: runs the base constructor, then installs its
// vtable (0x141F47F48). Non-original form: the vtable store is written out because the class's virtual functions
// are not known yet.

struct sub_000000014128A040_Base
{
    void* pVTable;                                   // +0x00

    sub_000000014128A040_Base();   // 0x000000014125B5B0
};

extern void* g_0000000141F47F48[];   // 0x0000000141F47F48

struct sub_000000014128A040_Object : sub_000000014128A040_Base
{
    sub_000000014128A040_Object();
};

// 0x000000014128A040
sub_000000014128A040_Object::sub_000000014128A040_Object()
{
    pVTable = g_0000000141F47F48;
}
