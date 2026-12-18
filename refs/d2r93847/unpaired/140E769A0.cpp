// Source/D2Render/terrain.cpp
// The terrain object's +0xF8 pointer, or the settings block's +0x2EF58 pointer without a terrain object. Written
// from the disassembly.

struct sub_0000000140E769A0_Terrain
{
    char _unk0x00[0xF8];
    void* pValue;                                    // +0xF8
};

extern sub_0000000140E769A0_Terrain* g_00000001434FCB08;   // 0x00000001434FCB08
unsigned char* sub_0000000140E21140();   // 0x0000000140E21140

// 0x0000000140E769A0
void* sub_0000000140E769A0()
{
    if (g_00000001434FCB08)
    {
        return g_00000001434FCB08->pValue;
    }

    return *reinterpret_cast<void**>(sub_0000000140E21140() + 0x2EF58);
}
