// Constructor: the handle from 0x1411715F0 at +0x00, everything else zero. Written from the disassembly.

void* sub_00000001411715F0();   // 0x00000001411715F0

struct sub_000000014117CBA0_Pair
{
    void* pFirst;
    void* pSecond;
};

struct sub_000000014117CBA0_Object
{
    void* pHandle;                                   // +0x00
    void* p08;                                       // +0x08
    void* p10;                                       // +0x10
    sub_000000014117CBA0_Pair t18;                   // +0x18
    int n28;                                         // +0x28
    bool b2C;                                        // +0x2C

    sub_000000014117CBA0_Object();
};

// 0x000000014117CBA0
sub_000000014117CBA0_Object::sub_000000014117CBA0_Object()
    : pHandle(sub_00000001411715F0()), p08(), p10(), t18(), n28(), b2C()
{
}
