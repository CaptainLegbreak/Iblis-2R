// Written by port/gen2.py from the disassembly.

typedef void (*PFN_sub_0000000140A76EC0)(void*, void*, void*, void*);

// 0x0000000140A76EC0
void sub_0000000140A76EC0(char* pThis, void* p2, void* p3, void* p4)
{
    char* pObject = *(char**)(pThis + 8);
    (*(PFN_sub_0000000140A76EC0*)(*(char**)pObject + 56))(pObject, p2, p3, p4);
}
