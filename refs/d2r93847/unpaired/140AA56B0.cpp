// Constructor: 0x140AA3BE0 initialises the object with 0, then the argument goes to +0x50 and the value at +0x00
// is 8 (sibling of 0x140AA5670).

struct sub_0000000140AA56B0_Object
{
    int nValue;                                      // +0x00
    char _unk0x04[0x4C];
    int nArg;                                        // +0x50

    sub_0000000140AA56B0_Object(int nArg);
    void Init(int nArg);   // 0x0000000140AA3BE0
};

// 0x0000000140AA56B0
sub_0000000140AA56B0_Object::sub_0000000140AA56B0_Object(int nValue50)
{
    Init(0);
    nArg = nValue50;
    nValue = 8;
}
