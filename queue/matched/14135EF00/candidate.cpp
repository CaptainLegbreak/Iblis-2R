// Written by port/gen2.py from the disassembly.

typedef void (*PFN_sub_000000014135EF00)(void*, void*, void*, void*);

// 0x000000014135EF00
void sub_000000014135EF00(char* pThis, void* p2, void* p3, void* p4)
{
    char* pObject = pThis;
    (*(PFN_sub_000000014135EF00*)(*(char**)pObject + 40))(pObject, p2, p3, p4);
}
