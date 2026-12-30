#include "D2Assert.h"
struct Request_1400F55C0;
int sub_0000000140C1F850(Request_1400F55C0* pRequest, char* szPath);   // 0x0000000140C1F850
// The size of a path buffer. Its body is here because the original knows which registers it leaves alone.
// 0x00000001400CCB70
static __declspec(noinline) int sub_00000001400CCB70() { return 0x104; }
int sub_0000000140C1FC20(Request_1400F55C0* pRequest, char* szPath, int nSize, const char* szName);   // 0x0000000140C1FC20
struct Cel_140C21A90
{
    int n00;                                // 0x00
    unsigned int nWidth;                    // 0x04
    unsigned int nHeight;                   // 0x08
    char pad0C[8];
    int n14;                                // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
};
struct CelFile_140C21A90
{
    char pad00[0x21];
    unsigned char nFrames;                  // 0x21
    unsigned char nFirst;                   // 0x22
    char pad23;
    unsigned char nDirections;              // 0x24
    bool bReady;                            // 0x25
    char pad26[2];
    int aOffsets[34];                       // 0x28
    char** ppData;                          // 0xB0
};
struct Cache_140C21A90
{
    unsigned char* pFlags;                  // 0x00
};

// Checks the pictures of a file that was read and clears a number in each; one that is too large is an error.
// 0x0000000140C21A90
void sub_0000000140C21A90(Cache_140C21A90* pCache, Request_1400F55C0* pRequest, CelFile_140C21A90* pFile)
{
    D2_ASSERT(pRequest);
    D2_ASSERT(pFile);
    D2_ASSERT(!(*pCache->pFlags & 1));
    D2_ASSERT(!pFile->bReady);
    char** const ppData = pFile->ppData;
    if (!*ppData)
        return;
    int nOffset = pFile->aOffsets[pFile->nFirst];
    for (unsigned int i = 0; i < (unsigned int)(pFile->nDirections * pFile->nFrames); ++i)
    {
        Cel_140C21A90* pCel = reinterpret_cast<Cel_140C21A90*>(*ppData + nOffset);
        if (pCel->n00 != 0 || pCel->nWidth > 256 || pCel->nHeight > 256)
        {
            char szName[0x104];
            sub_0000000140C1F850(pRequest, szName);
            char szPath[0x104];
            sub_0000000140C1FC20(pRequest, szPath, sub_00000001400CCB70(), szName);
            D2_ASSERT(false);
        }
        pCel->n18 = 0;
        nOffset += pCel->n1C + 0x23 + pCel->n14;
    }
    pFile->bReady = true;
}
