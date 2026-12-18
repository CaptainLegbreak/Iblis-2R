// Constructor of a class derived from the 0x14125B560 base: runs the base constructor, then installs its
// vtable (0x141F47E08). Non-original form: the vtable store is written out because the class's virtual functions
// are not known yet.

struct sub_0000000141289E90_Base
{
    void* pVTable;                                   // +0x00

    sub_0000000141289E90_Base();   // 0x000000014125B560
};

extern void* g_0000000141F47E08[];   // 0x0000000141F47E08

struct sub_0000000141289E90_Object : sub_0000000141289E90_Base
{
    sub_0000000141289E90_Object();
};

// 0x0000000141289E90
sub_0000000141289E90_Object::sub_0000000141289E90_Object()
{
    pVTable = g_0000000141F47E08;
}
