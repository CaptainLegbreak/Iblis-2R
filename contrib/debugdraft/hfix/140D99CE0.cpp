// Written from the disassembly by a translator (chat 2d-8osc); names without a source are placeholders.

struct Object_140D99CE0;
struct Object_140D99CE0_1;
struct Object_140D99CE0_1
{
    char _unk0x00[0x21D0];
    Object_140D99CE0* p21D8;                // 0x21D0
};
struct Object_140D99CE0
{
    char _unk0x00[0x68];
    void* ap70[1];                          // 0x68
};

// 0x0000000140D99CE0
void* sub_0000000140D99CE0(Object_140D99CE0_1* pArg1, int nArg2)
{
    Object_140D99CE0* pLocal1 = pArg1->p21D8;
    return pLocal1->ap70[nArg2];
}
