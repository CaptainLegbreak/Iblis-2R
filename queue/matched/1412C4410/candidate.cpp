// Ported by tools/clone_port.py from the verified 0x00000001412F7B00 (sub_00000001412F7B00): the same code once relocations are masked.
// Written by port/autogen.py from the disassembly.

void Run(char* pThis, void* p2, void* p3, void* p4);   // 0x00000001412C1630

// 0x00000001412C4410
void sub_00000001412C4410(char* pThis, void* p2, void* p3, void* p4)
{
    Run(pThis + 8, p2, p3, p4);
}
