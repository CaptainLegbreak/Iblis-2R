// Written by port/gen2.py from the disassembly.

typedef void (*PFN_sub_000000014131B810)(void*, void*, void*, void*);

// 0x000000014131B810
void sub_000000014131B810(char* pThis, void* p2, void* p3, void* p4)
{
    char* pObject = *(char**)(pThis + 8);
    (*(PFN_sub_000000014131B810*)(*(char**)pObject + 136))(pObject, p2, p3, p4);
}
