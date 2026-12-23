// Accessor shape read from the disassembly.

struct Registry_1405A5040;
void sub_00000001409283E0(Registry_1405A5040* pRegistry, unsigned int nEntity);   // 0x00000001409283E0

// 0x0000000140929220
void sub_0000000140929220(void* pArg0, void* pArg1, int nArg2)
{
    return sub_00000001409283E0((Registry_1405A5040*)pArg1, nArg2);
}
