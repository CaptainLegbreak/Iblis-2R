struct Params_140E363B0
{
    int n00;                    // 0x00
    int n04;                    // 0x04
    int n08;                    // 0x08
    int n0C;                    // 0x0C
    int n10;                    // 0x10
    char a14[0x10];
    int n24;                    // 0x24
    char a28[0x10];
    void* p38;                  // 0x38
    void* p40;                  // 0x40
    void* p48;                  // 0x48
    char a50[8];
    void* p58;                  // 0x58
    char a60[0xC];
    int n6C;                    // 0x6C
    int n70;                    // 0x70
    char a74[4];
    int n78;                    // 0x78
    int n7C;                    // 0x7C
    int n80;                    // 0x80
    int n84;                    // 0x84
};

struct Desc_140E363B0
{
    int nType;                  // 0x00
    int n04;                    // 0x04
    int n08;                    // 0x08
    int n0C;                    // 0x0C
    int nPitch;                 // 0x10
    int nAlign;                 // 0x14
    int n18;                    // 0x18
    int n1C;                    // 0x1C
    int n20;                    // 0x20
    int n24;                    // 0x24
    int n28;                    // 0x28
    int n2C;                    // 0x2C
    void* p30;                  // 0x30
    void* p38;                  // 0x38
    void* p40;                  // 0x40
    void* p48;                  // 0x48
    int n50;                    // 0x50
    int n54;                    // 0x54
    int n58;                    // 0x58
    int n5C;                    // 0x5C
    int nHeaderSize;            // 0x60
    void* pContext;             // 0x68
    void* p70;                  // 0x70
    void* p78;                  // 0x78
};

// Fills a descriptor from the parameters: the type and header size follow the two mode flags, the pitch is the
// width plus 0x147 rounded down to a multiple of 8, and the rest is copied across.
// 0x0000000140E363B0
void sub_0000000140E363B0(Desc_140E363B0* pDesc, const Params_140E363B0* pParams, void* pContext)
{
    int nHeaderSize;
    if (pParams->n70 == 0)
    {
        nHeaderSize = pParams->n6C ? 0x10 : 0x18;
        pDesc->nType = pParams->n6C ? 0x105 : 0x106;
    }
    else if (pParams->n6C == 0)
    {
        pDesc->nType = 0x107;
        nHeaderSize = 0x10;
    }
    else
    {
        pDesc->nType = 0x102;
        nHeaderSize = 0xC;
    }
    pDesc->n04 = pParams->n78;
    pDesc->n08 = pParams->n7C;
    pDesc->nAlign = 8;
    pDesc->n0C = pParams->n10;
    pDesc->nPitch = (pParams->n04 + 0x147) & ~7;
    pDesc->n18 = pParams->n08;
    pDesc->n1C = pParams->n0C;
    pDesc->n20 = pParams->n80;
    pDesc->n24 = pParams->n84;
    pDesc->n28 = pParams->n6C;
    pDesc->n2C = pParams->n70;
    pDesc->p30 = pParams->p38;
    pDesc->p38 = pParams->p40;
    pDesc->p40 = pParams->p48;
    pDesc->p48 = nullptr;
    pDesc->n50 = pParams->n10;
    pDesc->n54 = pParams->n24;
    pDesc->n58 = pParams->n24;
    pDesc->n5C = pParams->n10;
    pDesc->nHeaderSize = nHeaderSize;
    pDesc->pContext = pContext;
    pDesc->p70 = pParams->p58;
    pDesc->p78 = nullptr;
}
