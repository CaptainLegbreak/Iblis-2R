// Written by port/gen2.py from the disassembly.

typedef void (*PFN_sub_0000000141395E00)(void*, void*, void*, void*);

// 0x0000000141395E00
void sub_0000000141395E00(char* pThis, void* p2, void* p3, void* p4)
{
    char* pObject = *(char**)(pThis + 24);
    (*(PFN_sub_0000000141395E00*)(*(char**)pObject + 8))(pObject, p2, p3, p4);
}
