// Written by port/gen2.py from the disassembly.

typedef void (*PFN_sub_00000001412433E0)(void*, void*, void*, void*);

// 0x00000001412433E0
void sub_00000001412433E0(char* pThis, void* p2, void* p3, void* p4)
{
    char* pObject = pThis;
    (*(PFN_sub_00000001412433E0*)(*(char**)pObject + 72))(pObject, p2, p3, p4);
}
