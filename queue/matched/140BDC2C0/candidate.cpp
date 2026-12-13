// Accessor shape read from the disassembly.

void sub_000000014157AA04(void* a0);   // 0x000000014157AA04
// iblis: differs the other declaration takes no parameters; this call passes its arguments in registers

// 0x0000000140BDC2C0
void sub_0000000140BDC2C0(void* p0, void* p1)
{
    sub_000000014157AA04(p1);
}
