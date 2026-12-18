// Source/D2Prism/D2Prism.cpp
// With the override flag 0x1433FD6E0 set, the inverse of the argument; otherwise whether the settings byte at
// +0x8E63 of 0x140E21140's block is 1. Written from the disassembly.

extern bool g_00000001433FD6E0;   // 0x00000001433FD6E0
unsigned char* sub_0000000140E21140();   // 0x0000000140E21140

// 0x0000000140658310
bool sub_0000000140658310(bool bValue)
{
    if (g_00000001433FD6E0)
    {
        return !bValue;
    }

    return sub_0000000140E21140()[0x8E63] == 1;
}
