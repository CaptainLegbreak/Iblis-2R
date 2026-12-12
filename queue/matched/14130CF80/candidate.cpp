// Written by port/gen2.py from the disassembly.

typedef void (*PFN_sub_000000014130CF80)(void*, void*, void*, void*);

// 0x000000014130CF80
void sub_000000014130CF80(char* pThis, void* p2, void* p3, void* p4)
{
    char* pObject = *(char**)(pThis + 240);
    (*(PFN_sub_000000014130CF80*)(*(char**)pObject + 24))(pObject, p2, p3, p4);
}
