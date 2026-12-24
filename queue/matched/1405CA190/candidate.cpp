// Accessor shape read from the disassembly.

struct Registry_1404CE0C0;
void sub_00000001405B1800(Registry_1404CE0C0& tRegistry, unsigned int nEntity);   // 0x00000001405B1800

// 0x00000001405CA190
void sub_00000001405CA190(void* pArg0, void* pArg1, int nArg2)
{
    return sub_00000001405B1800(*(Registry_1404CE0C0*)pArg1, nArg2);
}
