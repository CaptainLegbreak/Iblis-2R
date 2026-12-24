// Written by port/gen2.py from the disassembly.

typedef void (*PFN_sub_00000001408C07A0)(void*, void*, void*, void*);

// 0x00000001408C07A0
void sub_00000001408C07A0(char* pThis, void* p2, void* p3, void* p4)
{
    char* pObject = pThis;
    (*(PFN_sub_00000001408C07A0*)(*(char**)pObject + 64))(pObject, p2, p3, p4);
}
