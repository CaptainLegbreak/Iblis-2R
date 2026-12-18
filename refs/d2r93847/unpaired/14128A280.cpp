// Constructor of a class derived from the 0x14125B560 base: runs the base constructor, then installs its
// vtable (0x141F47D48). Non-original form: the vtable store is written out because the class's virtual functions
// are not known yet.

struct sub_000000014128A280_Base
{
    void* pVTable;                                   // +0x00

    sub_000000014128A280_Base();   // 0x000000014125B560
};

extern void* g_0000000141F47D48[];   // 0x0000000141F47D48

struct sub_000000014128A280_Object : sub_000000014128A280_Base
{
    sub_000000014128A280_Object();
};

// 0x000000014128A280
sub_000000014128A280_Object::sub_000000014128A280_Object()
{
    pVTable = g_0000000141F47D48;
}
