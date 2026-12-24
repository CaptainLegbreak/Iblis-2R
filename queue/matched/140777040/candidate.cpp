// Written by port/gen2.py from the disassembly.

typedef void (*PFN_sub_0000000140777040)(void*, void*, void*, void*);

// 0x0000000140777040
void sub_0000000140777040(char* pThis, void* p2, void* p3, void* p4)
{
    char* pObject = pThis;
    (*(PFN_sub_0000000140777040*)(*(char**)pObject + 16))(pObject, p2, p3, p4);
}
