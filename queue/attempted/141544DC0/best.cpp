unsigned short sub_000000014153E940(const unsigned char* pBytes);   // 0x000000014153E940
unsigned sub_000000014153F3C0(const unsigned char* pData, int nBitPos, int nCount, bool bSigned);   // 0x000000014153F3C0

struct Context_141544DC0
{
    char aPad00[0x24];
    int nVersion;                           // 0x24
};

struct Mode_141544DC0
{
    char aPad00[8];
    unsigned char b08;                      // 0x08
    unsigned char b09;                      // 0x09
    unsigned short w0A;                     // 0x0A
    unsigned int nFlags;                    // 0x0C
    unsigned char a10[6];                   // 0x10
    unsigned int n18;                       // 0x18
    unsigned char b1C;                      // 0x1C
    unsigned short a1E[6];                  // 0x1E
    unsigned char b2A;                      // 0x2A
    unsigned char b2B;                      // 0x2B
    unsigned char b2C;                      // 0x2C
    unsigned short a2E[4];                  // 0x2E
};

// Fills a mode record from entry nIndex of a packed descriptor table: a kind in the low nibble of byte 4, flag bits in
// bytes 4 to 6 (bytes 6's two low bits swap meaning after version 0x11), six little-endian words, and four 12-bit
// fields from a block whose position depends on byte 0x20.
// 0x0000000141544DC0
void sub_0000000141544DC0(Context_141544DC0* pContext, const unsigned char* pData, void* pUnused, unsigned char nIndex,
                          Mode_141544DC0* pMode)
{
    const unsigned char* p = pData + (1 + (size_t)nIndex * 2);
    switch ((unsigned)(p[4] & 0xF))
    {
    case 0:
        pMode->nFlags |= 0x10;
        break;
    case 1:
        pMode->nFlags |= 0x30;
        break;
    case 2:
        pMode->nFlags |= 0x20;
        break;
    case 3:
        pMode->nFlags |= 0x60;
        break;
    case 4:
        pMode->nFlags |= 0x40;
        break;
    case 5:
        pMode->nFlags = 0xC0;
        break;
    case 6:
        pMode->nFlags = 0x80;
        break;
    case 7:
        pMode->nFlags = 0x90;
        break;
    }
    if (p[4] & 0x10)
        pMode->nFlags |= 0x8000;
    if (p[4] & 0x20)
        pMode->nFlags |= 0x4000;
    if (p[4] & 0x40)
        pMode->nFlags |= 0x2000;
    if (p[4] & 0x80)
        pMode->nFlags |= 0x1000;
    if (p[5] & 0x01)
        pMode->nFlags |= 0x400;
    if (p[5] & 0x02)
        pMode->nFlags |= 0x800;
    if (p[5] & 0x04)
        pMode->nFlags |= 0x100;
    if (p[5] & 0x08)
        pMode->nFlags |= 0x200;
    if (p[5] & 0x10)
        pMode->nFlags |= 0x1;
    if (p[5] & 0x20)
        pMode->nFlags |= 0x8;
    if (p[5] & 0x40)
        pMode->nFlags |= 0x2;
    if (p[5] & 0x80)
        pMode->nFlags |= 0x4;
    if (pContext->nVersion > 0x11)
    {
        if (p[6] & 0x02)
            pMode->nFlags |= 0x100000;
        if (p[6] & 0x01)
            pMode->nFlags |= 0x10000;
    }
    else
    {
        if (p[6] & 0x01)
            pMode->nFlags |= 0x100000;
        if (p[6] & 0x02)
            pMode->nFlags |= 0x10000;
    }
    pMode->a10[0] = p[0];
    pMode->a10[1] = p[1];
    pMode->a10[2] = p[2];
    pMode->a10[3] = p[3];
    pMode->a10[4] = p[7];
    pMode->a10[5] = p[8];
    pMode->b08 = p[6] >> 2;
    pMode->b09 = p[0x1D] & 0x7F;
    pMode->n18 = sub_000000014153E940(p + 9);
    pMode->a1E[0] = sub_000000014153E940(p + 0xC);
    pMode->a1E[1] = sub_000000014153E940(p + 0xE);
    pMode->a1E[2] = sub_000000014153E940(p + 0x10);
    pMode->a1E[3] = sub_000000014153E940(p + 0x12);
    pMode->a1E[4] = sub_000000014153E940(p + 0x14);
    pMode->a1E[5] = sub_000000014153E940(p + 0x16);
    pMode->b1C = p[0xB];

    unsigned int nOffset = 0x21;
    if (p[0x20] == 2)
        nOffset = 0x2A;
    else if (p[0x20] == 3)
        nOffset = 0x33;
    pMode->b2A = 0;
    pMode->b2B = p[nOffset + 1];
    pMode->b2C = p[nOffset + 5];
    pMode->a2E[0] = (unsigned short)sub_000000014153F3C0(p + nOffset + 2, 0, 12, false);
    pMode->a2E[1] = (unsigned short)sub_000000014153F3C0(p + nOffset + 3, 4, 12, false);
    pMode->a2E[2] = (unsigned short)sub_000000014153F3C0(p + nOffset + 6, 0, 12, false);
    pMode->a2E[3] = (unsigned short)sub_000000014153F3C0(p + nOffset + 7, 4, 12, false);
    pMode->w0A = 0;
}
