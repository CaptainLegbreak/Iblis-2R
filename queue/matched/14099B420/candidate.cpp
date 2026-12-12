// Written by port/gen2.py from the disassembly.

typedef void (*PFN_sub_000000014099B420)(void*, void*, void*, void*);

// 0x000000014099B420
void sub_000000014099B420(char* pThis, void* p2, void* p3, void* p4)
{
    char* pObject = *(char**)(pThis + 304);
    (*(PFN_sub_000000014099B420*)(*(char**)pObject + 40))(pObject, p2, p3, p4);
}
