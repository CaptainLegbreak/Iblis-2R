// Unless the room already has data at 0x58 or flag 0x100000 is set, runs the room setup for the act and sets the
// level's draw flags byte (5, plus 2 when bit 0 of the byte at 0x110 is clear). Asserts on a missing level. Then
// rooms of type above 1 get sub_00000001402C8FD0 with 1.
#include "D2Assert.h"

struct Level_1402C9080
{
    char unk0x000[0x110];
    unsigned char nFlags110;                // 0x110
    char unk0x111[0x844 - 0x111];
    unsigned char nDrawFlags;               // 0x844
};
struct D2DrlgLevelStrc
{
    char unk0x000[0x1C8];
    Level_1402C9080* pLevel1C8;             // 0x1C8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x50];
    unsigned int dwFlags;                   // 0x50
    char unk0x54[0x58 - 0x54];
    void* p58;                              // 0x58
    char unk0x60[0x70 - 0x60];
    unsigned char nType;                    // 0x70
    char unk0x71[0x90 - 0x71];
    D2DrlgLevelStrc* pLevel;                 // 0x90
};

void DRLGACTIVATE_CreateRoom(unsigned char nAct, D2DrlgRoomStrc* pRoomEx);   // 0x00000001402C8F10
void sub_00000001402C8FD0(void* pValue, unsigned char nFlags);   // 0x00000001402C8FD0
// iblis: differs the flag is passed in dl here (a byte), where other units pass an int

// 0x00000001402C9080
void sub_00000001402C9080(unsigned char nAct, D2DrlgRoomStrc* pRoomEx)
{
    if (!pRoomEx->p58 && !(pRoomEx->dwFlags & 0x100000))
    {
        Level_1402C9080* pLevel = pRoomEx->pLevel->pLevel1C8;
        DRLGACTIVATE_CreateRoom(nAct, pRoomEx);
        D2_ASSERT(pLevel);
        pLevel->nDrawFlags = (~(pLevel->nFlags110 << 1) & 2) | 5;
    }
    if (pRoomEx->nType > 1)
        sub_00000001402C8FD0(pRoomEx, 1);
}
