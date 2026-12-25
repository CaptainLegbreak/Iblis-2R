// Ported by tools/clone_port.py from the verified 0x0000000140A444E0 (sub_0000000140A444E0): the same code once relocations are masked.
void sub_00000001412C0D40(void* p1, void* p2, void* p3, void* p4);   // 0x00000001412C0D40

// 0x00000001412C44C0
void sub_00000001412C44C0(char* pThis, void* p2, void* p3, void* p4)
{
    sub_00000001412C0D40(*(void**)(pThis + 8), p2, p3, p4);
}
