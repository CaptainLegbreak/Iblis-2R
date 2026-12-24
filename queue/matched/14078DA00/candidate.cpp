// Written by port/gen2.py from the disassembly.

typedef void (*PFN_sub_000000014078DA00)(void*, void*, void*, void*);

// 0x000000014078DA00
void sub_000000014078DA00(char* pThis, void* p2, void* p3, void* p4)
{
    char* pObject = pThis;
    (*(PFN_sub_000000014078DA00*)(*(char**)pObject + 32))(pObject, p2, p3, p4);
}
