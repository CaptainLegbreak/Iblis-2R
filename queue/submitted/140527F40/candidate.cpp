struct D2UnknownStrc
{
    char unk0x0000[0xEEE8];
    int nEEE8;                              // 0xEEE8
};

D2UnknownStrc* sub_000000014085BA30();   // 0x000000014085BA30
// iblis: differs 0x140648E30 declares it void() because it ignores the result; it returns the object whose field this sets

// 0x0000000140527F40
bool sub_0000000140527F40()
{
    sub_000000014085BA30()->nEEE8 = 1;
    return true;
}
