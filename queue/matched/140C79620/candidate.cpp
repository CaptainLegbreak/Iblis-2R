// Written by port/gen2.py from the disassembly.

typedef void (*PFN_sub_0000000140C79620)(void*, void*, void*, void*);

// 0x0000000140C79620
void sub_0000000140C79620(char* pThis, void* p2, void* p3, void* p4)
{
    char* pObject = *(char**)(pThis + 16);
    (*(PFN_sub_0000000140C79620*)(*(char**)pObject + 96))(pObject, p2, p3, p4);
}
