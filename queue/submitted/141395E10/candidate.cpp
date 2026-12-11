// Written by port/gen2.py from the disassembly.

typedef void (*PFN_sub_0000000141395E10)(void*, void*, void*, void*);

// 0x0000000141395E10
void sub_0000000141395E10(char* pThis, void* p2, void* p3, void* p4)
{
    char* pObject = *(char**)(pThis + 24);
    (*(PFN_sub_0000000141395E10*)(*(char**)pObject + 0))(pObject, p2, p3, p4);
}
