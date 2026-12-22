#include "D2Assert.h"

struct State_1403846E0
{
    char pad00[0x1C];
    bool b1C;                               // 0x1C
};
struct Client
{
    char pad000[0x638];
    State_1403846E0 tState;                 // 0x638
};
struct Player
{
    char pad00[0xF0];
    Client* pClient;                        // 0xF0
};
struct Unit
{
    int type;                              // 0x00
    int nClass;                             // 0x04
    int n08;                                // 0x08
    int mode;                              // 0x0C
    Player* pPlayer;                        // 0x10
    char pad18[0x124 - 0x18];
    unsigned int flags;                    // 0x124
    unsigned int secondaryFlags;                  // 0x128
};
struct Game
{
    char pad000[0x170];
    int frame;                             // 0x170
};

void Event(Game*,Unit*,int,unsigned,void*,int,int,int); // 0x0000000140336310
int sub_00000001403841A0(Game* pGame, Unit* pUnit);   // 0x00000001403841A0
void sub_0000000140383FD0(Game* pGame, Unit* pUnit);   // 0x0000000140383FD0
bool sub_00000001403843B0(Game* pGame, Unit* pUnit);   // 0x00000001403843B0

inline bool IsDead_1403846E0(Unit* pUnit)
{
    if (pUnit == nullptr || (pUnit->flags & 0x10000))
        return true;
    switch (pUnit->type)
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 17;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 12;
    default:
        if (pUnit->secondaryFlags & 0x4000000)
            return true;
        return false;
    }
}

inline Client* GetClient_1403846E0(Unit* pUnit)
{
    D2_ASSERT(pUnit->type == 0 && pUnit->pPlayer->pClient);
    return pUnit->pPlayer->pClient;
}

// Sets the next event of a living unit and, when it can act, flags its client.
// 0x00000001403846E0
void sub_00000001403846E0(Game* pGame, Unit* pUnit, int nArg1, int nArg2)
{
    Event(pGame, pUnit, 3, pGame->frame + 1, nullptr, nArg1, nArg2, 0);
    if (IsDead_1403846E0(pUnit))
        return;
    if (!sub_00000001403841A0(pGame, pUnit))
        return;
    sub_0000000140383FD0(pGame, pUnit);
    if (!sub_00000001403843B0(pGame, pUnit))
        return;
    State_1403846E0* pState = &GetClient_1403846E0(pUnit)->tState;
    if (pState)
        pState->b1C = true;
}
