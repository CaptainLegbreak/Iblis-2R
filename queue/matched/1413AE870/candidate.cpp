// Written by port/gen2.py from the disassembly.

typedef void (*PFN_sub_00000001413AE870)(void*, void*, void*, void*);

// 0x00000001413AE870
void sub_00000001413AE870(char* pThis, void* p2, void* p3, void* p4)
{
    char* pObject = *(char**)(pThis + 8);
    (*(PFN_sub_00000001413AE870*)(*(char**)pObject + 0))(pObject, p2, p3, p4);
}
