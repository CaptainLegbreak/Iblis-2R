// Runs 0x14107D860 on the global 0x14336EAF0 with the object, the two arguments, 0x100 and 0; returns the object.
// Written from the disassembly.

extern unsigned char g_000000014336EAF0[];   // 0x000000014336EAF0
void sub_000000014107D860(void* pGlobal, void* pObject, void* pArg, int nValue, int nFlags, int nExtra);   // 0x000000014107D860

// 0x000000014065CEF0
void* sub_000000014065CEF0(void* pObject, void* pArg, int nValue)
{
    sub_000000014107D860(g_000000014336EAF0, pObject, pArg, nValue, 0x100, 0);
    return pObject;
}
