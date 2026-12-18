// "Not implemented" exception constructor: the base constructor 0x141BBC2E0 with the message and the argument,
// then the derived vtable 0x1420CCCF0. Written from the disassembly as a plain function.

struct sub_0000000141BBD410_Exception
{
    const void* pVtable;
};

void sub_0000000141BBC2E0(sub_0000000141BBD410_Exception* pException, const char* szMessage, void* pArg);   // 0x0000000141BBC2E0
extern const void* const g_00000001420CCCF0;   // 0x00000001420CCCF0

// 0x0000000141BBD410
sub_0000000141BBD410_Exception* sub_0000000141BBD410(sub_0000000141BBD410_Exception* pException, void* pArg)
{
    sub_0000000141BBC2E0(pException, "Not implemented", pArg);
    pException->pVtable = &g_00000001420CCCF0;
    return pException;
}
