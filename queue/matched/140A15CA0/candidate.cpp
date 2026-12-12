// Written by port/gen2.py from the disassembly.

typedef void (*PFN_sub_0000000140A15CA0)(void*, void*, void*, void*);

// 0x0000000140A15CA0
void sub_0000000140A15CA0(char* pThis, void* p2, void* p3, void* p4)
{
    char* pObject = *(char**)(pThis + 184);
    (*(PFN_sub_0000000140A15CA0*)(*(char**)pObject + 368))(pObject, p2, p3, p4);
}
