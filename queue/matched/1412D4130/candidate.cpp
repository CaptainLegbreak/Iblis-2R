// Written by port/gen2.py from the disassembly.

typedef void (*PFN_sub_00000001412D4130)(void*, void*, void*, void*);

// 0x00000001412D4130
void sub_00000001412D4130(char* pThis, void* p2, void* p3, void* p4)
{
    char* pObject = pThis;
    (*(PFN_sub_00000001412D4130*)(*(char**)pObject + 40))(pObject, p2, p3, p4);
}
