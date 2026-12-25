// Ported by tools/clone_port.py from the verified 0x0000000140A444E0 (sub_0000000140A444E0): the same code once relocations are masked.
void sub_00000001412BD990(char* p1, void* p2, void* p3, void* p4);   // 0x00000001412BD990

// 0x00000001412C4280
void sub_00000001412C4280(char* pThis, void* p2, void* p3, void* p4)
{
    sub_00000001412BD990(*(char**)(pThis + 8), p2, p3, p4);
}
