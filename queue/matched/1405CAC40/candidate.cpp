// Accessor shape read from the disassembly.

struct Registry_1405B0CC0;
void sub_00000001405B0CC0(Registry_1405B0CC0* pRegistry, unsigned int nEntity);   // 0x00000001405B0CC0

// 0x00000001405CAC40
void sub_00000001405CAC40(void* pArg0, void* pArg1, int nArg2)
{
    return sub_00000001405B0CC0((Registry_1405B0CC0*)pArg1, nArg2);
}
