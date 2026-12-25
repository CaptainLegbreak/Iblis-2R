#include "D2Assert.h"
struct D2UnitStrc;
struct Client_1402C4330
{
    int nId;                                // 0x000
    int nState;                             // 0x004
    char pad008[0x628 - 0x08];
    Client_1402C4330* pNext;                     // 0x628
};
struct D2GameStrc
{
    char pad000[0x138];
    Client_1402C4330* pClientList;              // 0x138
};
struct Target_140313930;
void sub_00000001402C4210(Target_140313930* pTarget, D2UnitStrc* pUnit);   // 0x00000001402C4210
void Remove(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032A3A0

// Tells every client in the game about the unit, then removes it.
// 0x00000001402C4330
void sub_00000001402C4330(D2UnitStrc* pUnit, D2GameStrc* pGame)
{
    D2_ASSERT(pGame);
    for (Client_1402C4330* pClient = pGame->pClientList; pClient; pClient = pClient->pNext)
    {
        if (pClient->nState == 4)
            sub_00000001402C4210(reinterpret_cast<Target_140313930*>(pClient), pUnit);
    }
    Remove(pGame, pUnit);
}
