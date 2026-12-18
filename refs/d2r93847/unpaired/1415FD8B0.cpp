// Constructor: 0x1415FD0F0 initialises the object, then the value at +0x14 starts at -1.

struct sub_00000001415FD8B0_Object
{
    char _unk0x00[0x14];
    int nValue;                                      // +0x14

    sub_00000001415FD8B0_Object();
    void Init();   // 0x00000001415FD0F0
};

// 0x00000001415FD8B0
sub_00000001415FD8B0_Object::sub_00000001415FD8B0_Object()
{
    Init();
    nValue = -1;
}
