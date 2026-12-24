void sub_00000001405E88C0(unsigned int code, int n);   // 0x00000001405E88C0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// 0x00000001412A5740
void sub_00000001412A5740(long hr)
{
    sub_00000001405E88C0(hr == (long)0x8007000E ? 0xC0000017 : 0xC000001D, 1);
    __assume(0);
}
