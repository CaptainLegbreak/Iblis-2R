// Constructor of a class derived from the 0x1417BA590 base: runs the base constructor, then installs its
// vtable (0x14201BD28). Non-original form: the vtable store is written out because the class's virtual functions
// are not known yet.

struct sub_00000001417813F0_Base
{
    void* pVTable;                                   // +0x00

    sub_00000001417813F0_Base();   // 0x00000001417BA590
};

extern void* g_000000014201BD28[];   // 0x000000014201BD28

struct sub_00000001417813F0_Object : sub_00000001417813F0_Base
{
    sub_00000001417813F0_Object();
};

// 0x00000001417813F0
sub_00000001417813F0_Object::sub_00000001417813F0_Object()
{
    pVTable = g_000000014201BD28;
}
