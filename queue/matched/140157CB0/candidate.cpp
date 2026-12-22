#include "D2Assert.h"

struct StatList;
struct StatRecord;
struct Object;
struct sub_00000001400E7A30_Object;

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

extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern int g_0000000141EC15F4;   // 0x0000000141EC15F4
extern unsigned char g_0000000141D6826D;   // 0x0000000141D6826D
D2UnitStrc* sub_0000000140073B10(int nId);   // 0x0000000140073B10
// iblis: differs the protected getter returns the player unit, seen here as D2UnitStrc
int sub_0000000140075CF0(D2UnitStrc* pUnit, int nUnused);   // 0x0000000140075CF0
void sub_00000001400CD890(D2UnitStrc* pUnit, int nValue);   // 0x00000001400CD890
void sub_00000001400E2A20(sub_00000001400E7A30_Object* pObject);   // 0x00000001400E2A20
StatRecord* sub_00000001400F94C0(unsigned char, int); // 0x1400F94C0
int GetTotal(StatList*,int,StatRecord*); // 0x0000000140250F10
void sub_0000000140143330(D2UnitStrc* pUnit, int nValue, int nExtra);   // 0x0000000140143330
void sub_0000000140147CC0(char nCode);   // 0x0000000140147CC0
void sub_00000001402A9C50(Object* o);   // 0x00000001402A9C50

// Marks the change and, for a living local player in mode 2 whose stat 0xA0000 (record 0xA of its version) is set,
// clears flag 0x40 and refreshes it (modes, effects and its path record).
// 0x0000000140157CB0
void sub_0000000140157CB0()
{
    g_0000000141EC15F4 = 1;
    D2UnitStrc* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    if (!pPlayer || g_0000000141D6826D)
        return;
    D2UnitStrc* pUnit = sub_0000000140073B10(g_PlayerIndex);
    if (!pUnit || pUnit->mode == 0x11)
        return;
    if (pPlayer->dwUnitType != 0 || pPlayer->mode != 2)
        return;
    StatList* pStats = pPlayer->stats;
    if (!pStats)
        return;
    StatRecord* pRecord = sub_00000001400F94C0(pPlayer->tableIndex, 0xA);
    if (!pRecord || !GetTotal(pStats, 0xA0000, pRecord))
        return;
    pPlayer->dwFlagEx &= ~0x40u;
    if (sub_0000000140075CF0(pPlayer, 3))
    {
        sub_00000001400E2A20((sub_00000001400E7A30_Object*)pPlayer);
        sub_00000001400CD890(pPlayer, 3);
        sub_0000000140143330(pPlayer, 3, 0);
    }
    sub_0000000140147CC0(0x49);
    D2_ASSERT(pPlayer->dwUnitType != 5);
    sub_00000001402A9C50(pPlayer->pPath);
}
