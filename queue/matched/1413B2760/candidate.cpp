// Accessor shape read from the disassembly.

void sub_0000000140AC9A80(void* a0, void* a1, void* a2);   // 0x0000000140AC9A80
// iblis: differs the other declaration takes no parameters; this call passes its arguments in registers

// 0x00000001413B2760
void sub_00000001413B2760(void* p0, void* p1, void** p2)
{
    sub_0000000140AC9A80(p0, p1, *p2);
}
