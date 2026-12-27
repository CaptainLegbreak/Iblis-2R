// Written from the disassembly by a translator (chat 2d-8osc); names without a source are placeholders.

struct Object_1409AD030;
struct Object_1409AD030
{
    char _unk0x00[0x50];
    int n58;                                // 0x50
};

// 0x00000001409AD030
void sub_00000001409AD030(Object_1409AD030* pArg1, int nArg2)
{
    Object_1409AD030* pLocal1 = pArg1;
    if (nArg2 != 0)
    {
        pLocal1->n58 &= -4194305;
        return;
    }
    pLocal1->n58 |= 0x400000;
}
