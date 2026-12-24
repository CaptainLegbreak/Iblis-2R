// Written by port/gen2.py from the disassembly.

typedef void (*PFN_sub_00000001409C0200)(void*, void*, void*, void*);

// 0x00000001409C0200
void sub_00000001409C0200(char* pThis, void* p2, void* p3, void* p4)
{
    char* pObject = *(char**)(pThis + 16);
    (*(PFN_sub_00000001409C0200*)(*(char**)pObject + 184))(pObject, p2, p3, p4);
}
