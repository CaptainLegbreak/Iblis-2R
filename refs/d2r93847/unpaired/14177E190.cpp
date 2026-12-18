// Constructor of a class derived from the 0x1417BA590 base: runs the base constructor, then installs its
// vtable (0x14201B8C0). Non-original form: the vtable store is written out because the class's virtual functions
// are not known yet.

struct sub_000000014177E190_Base
{
    void* pVTable;                                   // +0x00

    sub_000000014177E190_Base();   // 0x00000001417BA590
};

extern void* g_000000014201B8C0[];   // 0x000000014201B8C0

struct sub_000000014177E190_Object : sub_000000014177E190_Base
{
    sub_000000014177E190_Object();
};

// 0x000000014177E190
sub_000000014177E190_Object::sub_000000014177E190_Object()
{
    pVTable = g_000000014201B8C0;
}
