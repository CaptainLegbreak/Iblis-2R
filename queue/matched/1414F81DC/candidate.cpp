// Ported by tools/clone_port.py from the verified 0x00000001414F81D0 (sub_00000001414F81D0): the same code once relocations are masked.
typedef void (*PFN_sub_00000001414F81D0)(void*, void*, void*, void*);
extern PFN_sub_00000001414F81D0 LeaveCriticalSection;   // 0x000000014154E858

// 0x00000001414F81DC
void sub_00000001414F81DC(char* pThis, void* p2, void* p3, void* p4)
{
    LeaveCriticalSection(pThis + 48, p2, p3, p4);
}
