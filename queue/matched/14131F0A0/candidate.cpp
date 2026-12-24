// Written by port/gen2.py from the disassembly.

typedef void (*PFN_sub_000000014131F0A0)(void*, void*, void*, void*);

// 0x000000014131F0A0
void sub_000000014131F0A0(char* pThis, void* p2, void* p3, void* p4)
{
    char* pObject = *(char**)(pThis + 16);
    (*(PFN_sub_000000014131F0A0*)(*(char**)pObject + 72))(pObject, p2, p3, p4);
}
