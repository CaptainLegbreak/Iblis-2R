// Written by port/gen2.py from the disassembly.

typedef void (*PFN_sub_00000001409BCF10)(void*, void*, void*, void*);

// 0x00000001409BCF10
void sub_00000001409BCF10(char* pThis, void* p2, void* p3, void* p4)
{
    char* pObject = *(char**)(pThis + 48);
    (*(PFN_sub_00000001409BCF10*)(*(char**)pObject + 184))(pObject, p2, p3, p4);
}
