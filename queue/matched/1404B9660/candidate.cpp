struct D2UnknownStrc
{
    char unk0x0000[0xEED8];
    int nEEE8;                              // 0xEEE8
};

D2UnknownStrc* sub_00000001407EA880();   // 0x00000001407EA880
// iblis: differs 0x1405D9480 declares it void() because it ignores the result; it returns the object whose field this sets

// 0x00000001404B9660
bool sub_00000001404B9660()
{
    sub_00000001407EA880()->nEEE8 = 1;
    return true;
}
