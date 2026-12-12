// Accessor shape read from the disassembly.

void sub_000000014005F410(void*, int);   // 0x000000014005F410
// iblis: differs the other declaration takes no parameters; this call passes its arguments in registers

// 0x00000001408B8470
void sub_00000001408B8470(void* pArg0, void* pArg1, int nArg2)
{
    return sub_000000014005F410(pArg1, nArg2);
}
