#include <string.h>
void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct Patch_140AD9C80
{
    unsigned long long nControlOffset;      // 0x00
    long long nControlSize;                 // 0x08
    long long nDiffOffset;                  // 0x10
    long long nDiffSize;                    // 0x18
    long long nExtraOffset;                 // 0x20
    long long nExtraSize;                   // 0x28
    long long nNewSize;                     // 0x30
};

// bsdiff's offtin: a little-endian number whose top bit is the sign.
static __forceinline long long ReadOffset_140AD9C80(const unsigned char* p)
{
    long long n = p[7] & 0x7F;
    n = n << 8 | p[6];
    n = n << 8 | p[5];
    n = n << 8 | p[4];
    n = n << 8 | p[3];
    n = n << 8 | p[2];
    n = n << 8 | p[1];
    n = n << 8 | p[0];
    if (p[7] & 0x80)
        n = -n;
    return n;
}

// Reads the header of a binary patch: where its three parts lie and how long the result is. 8 is a bad patch.
// 0x0000000140AD9C80
unsigned char sub_0000000140AD9C80(const unsigned char* pData, unsigned long long nSize, Patch_140AD9C80* pPatch)
{
    if (nSize < 32)
    {
        sub_0000000140B57020("tact", 4, "<>", 0, "Failed to apply patch: expected at least %u bytes, but only got %llu", 32, nSize);
        return 8;
    }
    if (memcmp(pData, "ZBSDIFF1", 8) != 0)
    {
        sub_0000000140B57020("tact", 4, "<>", 0, "Failed to apply patch: invalid ZBSDIFF1 header bytes");
        return 8;
    }
    pPatch->nControlOffset = 32;
    pPatch->nControlSize = ReadOffset_140AD9C80(pData + 8);
    pPatch->nDiffOffset = pPatch->nControlSize + 32;
    pPatch->nDiffSize = ReadOffset_140AD9C80(pData + 16);
    pPatch->nExtraOffset = pPatch->nControlSize + 32 + pPatch->nDiffSize;
    pPatch->nExtraSize = nSize - pPatch->nExtraOffset;
    pPatch->nNewSize = ReadOffset_140AD9C80(pData + 24);
    return 0;
}
