// Written by port/gen2.py from the disassembly.

typedef void (*PFN_sub_00000001409A3090)(void*, void*, void*, void*);

// 0x00000001409A3090
void sub_00000001409A3090(char* pThis, void* p2, void* p3, void* p4)
{
    char* pObject = *(char**)(pThis + 184);
    (*(PFN_sub_00000001409A3090*)(*(char**)pObject + 368))(pObject, p2, p3, p4);
}
