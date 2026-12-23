// Accessor shape read from the disassembly.

struct Registry_14053C960;
void sub_0000000140621150(Registry_14053C960& tRegistry, unsigned int nEntity);   // 0x0000000140621150

// 0x0000000140639B00
void sub_0000000140639B00(void* pArg0, void* pArg1, int nArg2)
{
    return sub_0000000140621150(*(Registry_14053C960*)pArg1, nArg2);
}
