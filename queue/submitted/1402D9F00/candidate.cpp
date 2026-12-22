struct Stats_1402D9F00
{
    char pad0x00[0xC];
    int n0C;   // 0xC
    int n10;   // 0x10
    char pad0x14[0x4];
    int n18;   // 0x18
    int n1C;   // 0x1C
    int n20;   // 0x20
    int n24;   // 0x24
    int n28;   // 0x28
    int n2C;   // 0x2C
    int n30;   // 0x30
    int n34;   // 0x34
    int n38;   // 0x38
    char pad0x3C[0x4];
    int n40;   // 0x40
    char pad0x44[0x4];
    int nScale;   // 0x48
    int n4C;   // 0x4C
    char pad0x50[0x4];
    int n54;   // 0x54
    char pad0x58[0x10];
    int n68;   // 0x68
    int n6C;   // 0x6C
    int n70;   // 0x70
};

// 0x00000001402D9F00
void sub_00000001402D9F00(Stats_1402D9F00* pStats, int nScale)
{
    pStats->nScale = nScale;
    if (nScale == 0x80)
        return;
    pStats->n0C = pStats->n0C * nScale / 128;
    pStats->n10 = pStats->n10 * nScale / 128;
    pStats->n18 = pStats->n18 * nScale / 128;
    pStats->n1C = pStats->n1C * nScale / 128;
    pStats->n20 = pStats->n20 * nScale / 128;
    pStats->n24 = pStats->n24 * nScale / 128;
    pStats->n28 = pStats->n28 * nScale / 128;
    pStats->n2C = pStats->n2C * nScale / 128;
    pStats->n30 = pStats->n30 * nScale / 128;
    pStats->n34 = pStats->n34 * nScale / 128;
    pStats->n38 = pStats->n38 * nScale / 128;
    pStats->n40 = pStats->n40 * nScale / 128;
    pStats->n4C = pStats->n4C * nScale / 128;
    pStats->n54 = pStats->n54 * nScale / 128;
    pStats->n68 = pStats->n68 * nScale / 128;
    pStats->n6C = pStats->n6C * nScale / 128;
    pStats->n70 = pStats->n70 * nScale / 128;
}
