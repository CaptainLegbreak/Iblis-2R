#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc;
struct D2MissileStrc
{
    unsigned flags;
    D2UnitStrc* owner;
    D2UnitStrc* origin;
    D2UnitStrc* target;
    int missile, x, y, targetX, targetY, gfx, velocity, skill, level, loops;
    char payload48[0x14];
    int range;
    char payload60[8];
    int castId;
    char payload6C[4];
    int initializer, initArg, input9;
    char payload7C[0x1C];
};
D2UnitStrc* Create(D2GameStrc*, D2MissileStrc*);   // 0x0000000140407790

extern const int innerY[4];   // 0x000000014171F7F0
extern const int outerY[7];   // 0x000000014171F800
extern const int outerA[7];   // 0x000000014171F820
extern const int innerX[4];   // 0x000000014171F840
extern const int outerX[7];   // 0x000000014171F850
extern const int outerB[7];   // 0x000000014171F870

// Fires nCount missiles in a spreading pattern: one at (14, -14), then mirrored pairs and a single shot per ring.
// 0x00000001403B49C0
void sub_00000001403B49C0(D2GameStrc* pGame, int nCount, D2MissileStrc* pParams)
{
    int nLeft = nCount - 1;
    D2_ASSERT(nLeft < 40);
    pParams->targetX = 14;
    pParams->targetY = -14;
    Create(pGame, pParams);
    for (int i = 0; i < 7; ++i)
    {
        if (!nLeft)
            return;
        for (int j = 0; j < 4; ++j)
        {
            if (nLeft <= 0)
                break;
            pParams->targetX = outerA[i] * innerX[j];
            pParams->targetY = outerB[i] * innerY[j];
            Create(pGame, pParams);
            pParams->targetX = outerB[i] * innerX[j];
            pParams->targetY = outerA[i] * innerY[j];
            Create(pGame, pParams);
            nLeft -= 2;
        }
        pParams->targetX = outerX[i];
        pParams->targetY = outerY[i];
        Create(pGame, pParams);
        --nLeft;
    }
}
