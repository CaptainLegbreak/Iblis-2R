// Written by port/gen2.py from the disassembly.

typedef void (*PFN_sub_0000000140B22720)(void*, void*, void*, void*);

// 0x0000000140B22720
void sub_0000000140B22720(char* pThis, void* p2, void* p3, void* p4)
{
    char* pObject = *(char**)(pThis + 136);
    (*(PFN_sub_0000000140B22720*)(*(char**)pObject + 48))(pObject, p2, p3, p4);
}
