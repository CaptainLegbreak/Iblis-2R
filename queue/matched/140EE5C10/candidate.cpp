// Ported by tools/clone_port.py from the verified 0x0000000140EE72F0 (sub_0000000140EE72F0): the same code once relocations are masked.
typedef void (*PFN_sub_00000001414F81D0)(void*, void*, void*, void*);
extern PFN_sub_00000001414F81D0 LeaveCriticalSection;   // 0x000000014154E858

// 0x0000000140EE5C10
void sub_0000000140EE5C10(char* pThis, void* p2, void* p3, void* p4)
{
    LeaveCriticalSection(pThis + 72, p2, p3, p4);
}
