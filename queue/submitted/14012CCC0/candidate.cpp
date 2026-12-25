#include "D2Assert.h"

struct StatList;
struct StatRecord;
struct Object;
struct sub_00000001400D03A0_Object;

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int id;                                 // 0x08
    int mode;                         // 0x0C
    char unk0x10[0x28];
    Object* pPath;                          // 0x38
    char unk0x40[0x48];
    StatList* stats;                    // 0x88
    char unk0x90[0x94];
    unsigned int dwFlagEx;                  // 0x124
    char unk0x128[0x95];
    unsigned char tableIndex;                 // 0x1BD
};

extern int g_PlayerIndex;   // 0x0000000141DD2314
extern int g_0000000141DD231C;   // 0x0000000141DD231C
extern unsigned char g_0000000141C79061;   // 0x0000000141C79061
D2UnitStrc* sub_000000014006B290(int nId);   // 0x000000014006B290
// iblis: differs the protected getter returns the player unit, seen here as D2UnitStrc
int STATLIST_DeactivateTemporaryStates(D2UnitStrc* pUnit, int nUnused);   // 0x000000014006C1A0
void sub_00000001400B6300(D2UnitStrc* pUnit, int nValue);   // 0x00000001400B6300
void sub_00000001400CB3B0(D2UnitStrc* pUnit, int nUnused);   // 0x00000001400CB3B0
StatRecord* sub_00000001400DD5D0(unsigned char, int); // 0x1400DD5D0
int GetTotal(StatList*,int,StatRecord*); // 0x000000014020BB70
void UNITSND_UpdateUnitSound(D2UnitStrc* pUnit, int nValue, int nExtra);   // 0x000000014011DF10
void sub_0000000140120D50(void* pPacket, int nSize);   // 0x0000000140120D50
void sub_0000000140261EE0(Object* o);   // 0x0000000140261EE0

static inline void SendPacket_14012CCC0(unsigned char nPacket)
{
    sub_0000000140120D50(&nPacket, sizeof(nPacket));
}

// Marks the change and, for a living local player in mode 2 whose stat 0xA0000 (record 0xA of its version) is set,
// clears flag 0x40 and refreshes it (modes, effects and its path record).
// 0x000000014012CCC0
void sub_000000014012CCC0()
{
    g_0000000141DD231C = 1;
    D2UnitStrc* pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (!pPlayer || g_0000000141C79061)
        return;
    D2UnitStrc* pUnit = sub_000000014006B290(g_PlayerIndex);
    if (!pUnit || pUnit->mode == 0x11)
        return;
    if (pPlayer->dwUnitType != 0 || pPlayer->mode != 2)
        return;
    StatList* pStats = pPlayer->stats;
    if (!pStats)
        return;
    StatRecord* pRecord = sub_00000001400DD5D0(pPlayer->tableIndex, 0xA);
    if (!pRecord || !GetTotal(pStats, 0xA0000, pRecord))
        return;
    pPlayer->dwFlagEx &= ~0x40u;
    if (STATLIST_DeactivateTemporaryStates(pPlayer, 3))
    {
        // non-original: 0 stands for the second argument, which the original leaves out.
        sub_00000001400CB3B0(pPlayer, 0);
        sub_00000001400B6300(pPlayer, 3);
        UNITSND_UpdateUnitSound(pPlayer, 3, 0);
    }
    SendPacket_14012CCC0(0x49);
    D2_ASSERT(pPlayer->dwUnitType != 5);
    sub_0000000140261EE0(pPlayer->pPath);
}
