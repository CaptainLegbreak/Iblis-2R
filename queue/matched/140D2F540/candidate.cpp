// Written by port/gen2.py from the disassembly.

typedef void (*PFN_sub_0000000140D2F540)(void*, void*, void*, void*);

// 0x0000000140D2F540
void sub_0000000140D2F540(char* pThis, void* p2, void* p3, void* p4)
{
    char* pObject = *(char**)(pThis + 200);
    (*(PFN_sub_0000000140D2F540*)(*(char**)pObject + 320))(pObject, p2, p3, p4);
}
