// Accessor shape read from the disassembly.

void sub_00000001414E8158(void* a0);   // 0x00000001414E8158
// iblis: differs the other declaration takes no parameters; this call passes its arguments in registers

// 0x0000000140B616D0
void sub_0000000140B616D0(void* p0, void* p1)
{
    sub_00000001414E8158(p1);
}
