// 0x0000000140341A20  (converted draft)
// Converted by tools/codex_convert.py from Iblis-Codex's PATH_GetXPosition (1.14d 0x006488C0, Source/D2Common/PATH/Path.cpp).
// Struct layouts are Codex's made x64 (memory pool removed): a prediction an EQUAL match proves.
#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2CoordStrc;
struct D2DynamicPathStrc;
union D2FP32_16;
struct D2PathPointStrc;
struct D2UnitStrc;

struct D2CoordStrc
{
    int nX;
    int nY;
};
struct D2PathPointStrc
{
    unsigned short X;
    unsigned short Y;
};
union D2FP32_16
{
    struct
    {
        unsigned short wOffsetX;
        unsigned short wPosX;
        unsigned short wOffsetY;
        unsigned short wPosY;
    };
    struct
    {
        unsigned int dwPrecisionX;
        unsigned int dwPrecisionY;
    };
};
struct D2DynamicPathStrc
{
    union
    {
        D2FP32_16 tGameCoords;
        struct
        {
            unsigned short wOffsetX;
            unsigned short wPosX;
            unsigned short wOffsetY;
            unsigned short wPosY;
        };
        struct
        {
            unsigned int dwPrecisionX;
            unsigned int dwPrecisionY;
        };
    };
    int dwClientCoordX;
    int dwClientCoordY;
    D2PathPointStrc tTargetCoord;
    D2PathPointStrc tPrevTargetCoord;
    D2PathPointStrc tFinalTargetCoord;
    D2ActiveRoomStrc* pRoom;
    D2ActiveRoomStrc* pPreviousRoom;
    int dwCurrentPointIdx;
    int dwPathPoints;
    void* unk0x2C;
    D2UnitStrc* pUnit;
    unsigned int dwFlags;
    unsigned int unk0x38;
    unsigned int eType;
    unsigned int ePrevType;
    unsigned int dwUnitSize;
    unsigned int dwCollisionPattern;
    unsigned int nFootprintCollisionMask;
    unsigned int nMoveTestCollisionMask;
    unsigned short nCollidedWithMask;
    unsigned short unk0x56;
    D2UnitStrc* hTarget;
    unsigned int dwTargetType;
    unsigned int dwTargetId;
    unsigned char nDirection;
    unsigned char nNewDirection;
    unsigned char nDiffDirection;
    unsigned char unk0x67;
    unsigned char dwSpeed;
    unsigned char unk0x69;
    D2CoordStrc tDirectionVector;
    D2CoordStrc tVelocityVector;
    unsigned char unk0x7A[2];
    int dwVelocity;
    unsigned int nPreviousVelocity;
    int dwMaxVelocity;
    int dwAcceleration;
    int dwAccelerationsCounter;
    unsigned char nDist;
    unsigned char bDistMax;
    unsigned char nIDAStarInitFScore;
    unsigned char nStepNum;
    unsigned char nDistance;
    unsigned char unk0x95[3];
    int nDirOffset;
    D2PathPointStrc PathPoints[78];
    int nSavedStepsCount;
    D2PathPointStrc SavedSteps[10];
};




// 0x0000000140341A20
int PATH_GetXPosition(D2DynamicPathStrc* hPath)
{

    return hPath->tGameCoords.wPosX;
}
