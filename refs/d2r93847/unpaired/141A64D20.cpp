// Splits the top byte of 0x141A651D0(nValue, 0) into two 4-bit version fields of *pVersion and clears its last two
// fields. Written from the disassembly.

struct sub_0000000141A64D20_Version
{
    unsigned char nMajor;                            // +0x00
    unsigned char nMinor;                            // +0x01
    unsigned char nPatch;                            // +0x02
    unsigned char nBuild;                            // +0x03
};

unsigned int sub_0000000141A651D0(unsigned int nValue, unsigned int nId);   // 0x0000000141A651D0

// 0x0000000141A64D20
void sub_0000000141A64D20(unsigned int nValue, sub_0000000141A64D20_Version* pVersion)
{
    if (pVersion)
    {
        const unsigned int nTop = sub_0000000141A651D0(nValue, 0) >> 24;
        pVersion->nPatch = 0;
        pVersion->nBuild = 0;
        pVersion->nMajor = nTop >> 4;
        pVersion->nMinor = nTop & 0xF;
    }
}
