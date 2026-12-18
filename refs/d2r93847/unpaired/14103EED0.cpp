// Constructor of a class derived from the 0x14125B680 base: runs the base constructor, then installs its
// vtable (0x141E323C8). Non-original form: the vtable store is written out because the class's virtual functions
// are not known yet.

struct sub_000000014103EED0_Base
{
    void* pVTable;                                   // +0x00

    sub_000000014103EED0_Base();   // 0x000000014125B680
};

extern void* g_0000000141E323C8[];   // 0x0000000141E323C8

struct sub_000000014103EED0_Object : sub_000000014103EED0_Base
{
    sub_000000014103EED0_Object();
};

// 0x000000014103EED0
sub_000000014103EED0_Object::sub_000000014103EED0_Object()
{
    pVTable = g_0000000141E323C8;
}
