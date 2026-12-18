// Constructor of a class derived from the 0x1417BA590 base: runs the base constructor, then installs its
// vtable (0x14201AC28). Non-original form: the vtable store is written out because the class's virtual functions
// are not known yet.

struct sub_0000000141771EC0_Base
{
    void* pVTable;                                   // +0x00

    sub_0000000141771EC0_Base();   // 0x00000001417BA590
};

extern void* g_000000014201AC28[];   // 0x000000014201AC28

struct sub_0000000141771EC0_Object : sub_0000000141771EC0_Base
{
    sub_0000000141771EC0_Object();
};

// 0x0000000141771EC0
sub_0000000141771EC0_Object::sub_0000000141771EC0_Object()
{
    pVTable = g_000000014201AC28;
}
