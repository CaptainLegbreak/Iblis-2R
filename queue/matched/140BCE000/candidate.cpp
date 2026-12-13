// Accessor shape read from the disassembly.

void sub_0000000140B43A40(void* a0, void* a1, void* a2);   // 0x0000000140B43A40
// iblis: differs the other declaration takes no parameters; this call passes its arguments in registers

// 0x0000000140BCE000
void sub_0000000140BCE000(void* p0, void* p1, void** p2)
{
    sub_0000000140B43A40(p0, p1, *p2);
}
