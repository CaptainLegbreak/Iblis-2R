// Constructor of a class derived from the 0x14125B680 base: runs the base constructor, then installs its
// vtable (0x141F467E0). Non-original form: the vtable store is written out because the class's virtual functions
// are not known yet.

struct sub_0000000141277900_Base
{
    void* pVTable;                                   // +0x00

    sub_0000000141277900_Base();   // 0x000000014125B680
};

extern void* g_0000000141F467E0[];   // 0x0000000141F467E0

struct sub_0000000141277900_Object : sub_0000000141277900_Base
{
    sub_0000000141277900_Object();
};

// 0x0000000141277900
sub_0000000141277900_Object::sub_0000000141277900_Object()
{
    pVTable = g_0000000141F467E0;
}
