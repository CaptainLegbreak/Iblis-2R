// Sets up a box from two corners in whole units and a scale; does nothing when either size is 0.
#include <math.h>
struct Corners_141546B10
{
    short nX0, nY0, nZ0;                    // 0x00
    short nX1, nY1, nZ1;                    // 0x06
    short nScale;                           // 0x0C
    short nUsed;                            // 0x0E
};
struct Box_141546B10
{
    int nKind;                              // 0x00
    float fSizeX, fSizeY, fSizeZ;           // 0x04
    float fX, fY, fZ;                       // 0x10
    int nAxes;                              // 0x1C
    float fHalfX, fHalfY, fHalfZ;           // 0x20
    float fWideX, fWideY, fWideZ;           // 0x2C
    float f38;                              // 0x38
    char unk0x3C[0x14];
    float fFarX, fFarY, fFarZ;              // 0x50
    float fSquareX, fSquareY, fSquareZ;     // 0x5C
    float f68;                              // 0x68
    char unk0x6C[0x24];
    short n90;                              // 0x90
};

// 0x0000000141546B10
void sub_0000000141546B10(Box_141546B10* pBox, const Corners_141546B10* pCorners)
{
    if (pCorners->nScale == 0 || pCorners->nUsed == 0)
        return;
    pBox->nAxes = 3;
    pBox->fX = (float)pCorners->nX0;
    pBox->fY = (float)pCorners->nY0;
    pBox->fZ = (float)pCorners->nZ0;
    pBox->fSizeX = fabsf((float)(pCorners->nX1 - pCorners->nX0)) / (float)pCorners->nScale;
    pBox->fSizeY = fabsf((float)(pCorners->nY1 - pCorners->nY0)) / (float)pCorners->nScale;
    pBox->fSizeZ = fabsf((float)(pCorners->nZ1 - pCorners->nZ0)) / (float)pCorners->nScale;
    pBox->f68 = 1.0f;
    pBox->f38 = 3.0f;
    pBox->n90 = 250;
    pBox->fFarX = pBox->fSizeX * 6.0f;
    pBox->fFarY = pBox->fSizeY * 6.0f;
    pBox->fFarZ = pBox->fSizeZ * 6.0f;
    pBox->fHalfX = pBox->fSizeX * 0.5f;
    pBox->fHalfY = pBox->fSizeY * 0.5f;
    pBox->fHalfZ = pBox->fSizeZ * 0.5f;
    pBox->fSquareX = pBox->fSizeX * pBox->fSizeX * 2.0f;
    pBox->fSquareY = pBox->fSizeY * pBox->fSizeY * 2.0f;
    pBox->fSquareZ = pBox->fSizeZ * pBox->fSizeZ * 2.0f;
    pBox->fWideX = (pBox->fSizeX * 3.0f) * (pBox->fSizeX * 3.0f) * 2.0f;
    pBox->fWideY = (pBox->fSizeY * 3.0f) * (pBox->fSizeY * 3.0f) * 2.0f;
    pBox->fWideZ = (pBox->fSizeZ * 3.0f) * (pBox->fSizeZ * 3.0f) * 2.0f;
    pBox->nKind = 1;
}
