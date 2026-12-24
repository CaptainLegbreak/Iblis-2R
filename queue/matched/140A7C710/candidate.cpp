// Written by port/gen2.py from the disassembly.

typedef void (*PFN_sub_0000000140A7C710)(void*, void*, void*, void*);

// 0x0000000140A7C710
void sub_0000000140A7C710(char* pThis, void* p2, void* p3, void* p4)
{
    char* pObject = *(char**)(pThis + 336);
    (*(PFN_sub_0000000140A7C710*)(*(char**)pObject + 64))(pObject, p2, p3, p4);
}
