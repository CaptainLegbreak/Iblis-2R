// Constructor: the value at +0x00 starts at -1, then 0x1412A8970 initialises the rest.

struct sub_00000001412A87C0_Object
{
    int nValue;                                      // +0x00

    sub_00000001412A87C0_Object();
    void Init();   // 0x00000001412A8970
};

// 0x00000001412A87C0
sub_00000001412A87C0_Object::sub_00000001412A87C0_Object()
{
    nValue = -1;
    Init();
}
