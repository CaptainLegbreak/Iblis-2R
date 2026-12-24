#include "D2Assert.h"

struct SkillTxt_1402C5730
{
    char pad00[0x24];
    unsigned char nFlags;                   // 0x24
};
struct Skill_1402C5730
{
    SkillTxt_1402C5730* pTxt;               // 0x00
};
struct Holder
{
    char pad00[0x18];
    Skill_1402C5730* pFirst;                // 0x18
};
struct Unit
{
    int type;                               // 0x00
    int classId;                            // 0x04
    int id;                                 // 0x08
    int mode;                               // 0x0C
    char pad10[0x100 - 0x10];
    Holder* pPath;                           // 0x100
};
struct Game
{
    char pad000[0x170];
    unsigned int frame;                     // 0x170
};

int sub_0000000140334450(Game* game, Unit* unit, int nArg3, int nArg4, int nArg5);   // 0x0000000140334450
void sub_0000000140334610(Game* game, Unit* unit, int mode, int nArg4, int nArg5);   // 0x0000000140334610
// iblis: differs this caller passes two more arguments (r9 and the first stack slot), which the call keeps
void STATLIST_SetUnitStat(Unit* p, int stat, int value, unsigned short layer);   // 0x000000014020E5D0
void EVENT_SetEvent(Game* game, Unit* unit, int type, unsigned int frame, int param, int extra, int flags);   // 0x00000001402EC310

// Puts the unit back to its neutral mode (marking the frame for the modes that need it) and schedules its next
// two events.
// 0x00000001402C5730
void sub_00000001402C5730(Game* game, Unit* unit, int nArg3, int nArg4)
{
    D2_ASSERT(game);
    if (!sub_0000000140334450(game, unit, 1, 0, 1))
    {
        switch (unit->mode)
        {
        case 13:
            if (!unit->pPath || !unit->pPath->pFirst || !unit->pPath->pFirst->pTxt || !(unit->pPath->pFirst->pTxt->nFlags & 0x10))
                break;
        case 4:
        case 9:
        case 19:
            STATLIST_SetUnitStat(unit, 0xB7, game->frame, 0);
            break;
        }
        sub_0000000140334610(game, unit, 1, nArg3, nArg4);
    }
    EVENT_SetEvent(game, unit, 3, game->frame + 1, 0, 0, 0);
    EVENT_SetEvent(game, unit, 11, game->frame + 250, 0, 0, 0);
}
