// A constructor: { 0, a, b, 0 }.

struct sub_0000000140382E10_Record
{
    int nField0;                                     // +0x00
    int nField4;                                     // +0x04
    int nField8;                                     // +0x08
    int nFieldC;                                     // +0x0C

    sub_0000000140382E10_Record(int nValue4, int nValue8);
};

// 0x0000000140382E10
sub_0000000140382E10_Record::sub_0000000140382E10_Record(int nValue4, int nValue8)
{
    nField4 = nValue4;
    nField0 = 0;
    nFieldC = 0;
    nField8 = nValue8;
}
