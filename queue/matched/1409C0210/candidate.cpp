// Written by port/gen2.py from the disassembly.

typedef void (*PFN_sub_00000001409C0210)(void*, void*, void*, void*);

// 0x00000001409C0210
void sub_00000001409C0210(char* pThis, void* p2, void* p3, void* p4)
{
    char* pObject = *(char**)(pThis + 72);
    (*(PFN_sub_00000001409C0210*)(*(char**)pObject + 496))(pObject, p2, p3, p4);
}
