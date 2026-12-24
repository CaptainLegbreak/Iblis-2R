// Written by port/gen2.py from the disassembly.

typedef void (*PFN_sub_00000001409EF950)(void*, void*, void*, void*);

// 0x00000001409EF950
void sub_00000001409EF950(char* pThis, void* p2, void* p3, void* p4)
{
    char* pObject = pThis;
    (*(PFN_sub_00000001409EF950*)(*(char**)pObject + 104))(pObject, p2, p3, p4);
}
