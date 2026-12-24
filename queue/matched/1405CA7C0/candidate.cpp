// Accessor shape read from the disassembly.

struct Registry_1405B1400;
void sub_00000001405B1400(Registry_1405B1400* pRegistry, unsigned int nEntity);   // 0x00000001405B1400

// 0x00000001405CA7C0
void sub_00000001405CA7C0(void* pArg0, void* pArg1, int nArg2)
{
    return sub_00000001405B1400((Registry_1405B1400*)pArg1, nArg2);
}
