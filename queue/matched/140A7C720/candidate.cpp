// Written by port/gen2.py from the disassembly.

typedef void (*PFN_sub_0000000140A7C720)(void*, void*, void*, void*);

// 0x0000000140A7C720
void sub_0000000140A7C720(char* pThis, void* p2, void* p3, void* p4)
{
    char* pObject = *(char**)(pThis + 336);
    (*(PFN_sub_0000000140A7C720*)(*(char**)pObject + 56))(pObject, p2, p3, p4);
}
