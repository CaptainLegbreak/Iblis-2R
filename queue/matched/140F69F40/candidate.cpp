// Ported by tools/clone_port.py from the verified 0x0000000140F6B620 (sub_0000000140F6B620): the same code once relocations are masked.
typedef void (*PFN_sub_00000001415868F0)(void*, void*, void*, void*);
extern PFN_sub_00000001415868F0 LeaveCriticalSection;   // 0x00000001415DC818
// iblis: differs only used here through its pointer-argument ABI

// 0x0000000140F69F40
void sub_0000000140F69F40(char* pThis, void* p2, void* p3, void* p4)
{
    LeaveCriticalSection(pThis + 72, p2, p3, p4);
}
