// Constructor: 0x140AA3BE0 initialises the object with 0, then the value at +0x00 is 0x80.

struct sub_0000000140AA5BC0_Object
{
    int nValue;                                      // +0x00

    sub_0000000140AA5BC0_Object();
    void Init(int nArg);   // 0x0000000140AA3BE0
};

// 0x0000000140AA5BC0
sub_0000000140AA5BC0_Object::sub_0000000140AA5BC0_Object()
{
    Init(0);
    nValue = 0x80;
}
