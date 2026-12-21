#include "D2Assert.h"

struct Level_1402C9080
{
    char unk0x000[0x110];
    unsigned char nFlags110;                // 0x110
    char unk0x111[0x844 - 0x111];
    unsigned char nMode844;                 // 0x844
};

struct D2DrlgLevelStrc
{
    char unk0x000[0x1C8];
    Level_1402C9080* pLevel1C8;             // 0x1C8
};

struct D2DrlgRoomStrc
{
    char unk0x00[0x2A];
    unsigned short nTiles;                  // 0x2A
    char unk0x2C[0x50 - 0x2C];
    unsigned int dwFlags;                   // 0x50
    char unk0x54[0x58 - 0x54];
    void* p58;                              // 0x58
    char unk0x60[0x70 - 0x60];
    unsigned char nType;                    // 0x70
    char unk0x71[0x74 - 0x71];
    int nPresetKind;                        // 0x74
    char unk0x78[0x90 - 0x78];
    D2DrlgLevelStrc* pLevel;                // 0x90
};

void sub_00000001402C8FD0(void* pValue, unsigned char nFlags);   // 0x00000001402C8FD0
void sub_00000001402C8F10(unsigned char nAct, D2DrlgRoomStrc* pRoomEx);   // 0x00000001402C8F10

// Moves a loaded room to type 2 (and on to type 1), loading its tiles first when needed.
// 0x00000001402C9110
void sub_00000001402C9110(unsigned char nAct, D2DrlgRoomStrc* pRoom)
{
    unsigned int dwFlags = pRoom->dwFlags;
    if (!(dwFlags & 0x1000000))
        return;
    if (pRoom->nPresetKind == 2 && !(dwFlags & 0x2000000))
        return;
    if (pRoom->nType <= 2)
        return;
    sub_00000001402C8FD0(pRoom, 2);
    if (!pRoom->nTiles)
        return;
    if (!pRoom->p58 && !(pRoom->dwFlags & 0x100000))
    {
        Level_1402C9080* pLevel = pRoom->pLevel->pLevel1C8;
        sub_00000001402C8F10(nAct, pRoom);
        D2_ASSERT(pLevel);
        pLevel->nMode844 = (pLevel->nFlags110 & 1) ? 5 : 7;
    }
    if (pRoom->nType > 1)
        sub_00000001402C8FD0(pRoom, 1);
}
