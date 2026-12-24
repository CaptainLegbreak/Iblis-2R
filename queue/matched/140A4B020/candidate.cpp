// Written by port/gen2.py from the disassembly.

typedef void (*PFN_sub_0000000140A4B020)(void*, void*, void*, void*);

// 0x0000000140A4B020
void sub_0000000140A4B020(char* pThis, void* p2, void* p3, void* p4)
{
    char* pObject = pThis;
    (*(PFN_sub_0000000140A4B020*)(*(char**)pObject + 160))(pObject, p2, p3, p4);
}
