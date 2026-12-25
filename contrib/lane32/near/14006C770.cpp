// Clears flag 0x10000 on the unit and sets flag 4 unless it is a monster whose stats lack bit 2 of byte 5;
// for a player, then runs feature 12 if the global switch is on and it is not active yet.

struct MonsterStats
{
    char _unk0x00[0x5];
    unsigned char flags;                             // +0x05
};

struct Unit
{
    int type;                                        // +0x00
    int classId;                                     // +0x04
    char _unk0x08[0x11C];
    unsigned int flags;                              // +0x124
    char _unk0x128[0x95];
    unsigned char tableIndex;                        // +0x1BD
};

extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
MonsterStats* sub_0000000140067150(unsigned char, int); // 0x140067150
extern bool g_0000000141DDF000[];   // 0x0000000141DDF000
void sub_0000000140090750(int, int); // 0x140090750

static inline int Flag_14006C770(MonsterStats* pStats, int nMask) { return pStats->flags & nMask; }
static inline int Flag2_14006C770(MonsterStats* pStats, int nMask) { if (!pStats) return 0; return pStats->flags & nMask; } 
// 0x000000014006C770
void sub_000000014006C770(Unit* pUnit)
{
    pUnit->flags &= ~0x10000u;
    if (pUnit->type == 1)
    {
        MonsterStats* pStats = sub_0000000140067150(pUnit->tableIndex, pUnit->classId);
        if (Flag2_14006C770(pStats, 2))
            pUnit->flags |= 4;
    }
    else
        pUnit->flags |= 4;
    if (pUnit->type == 0 && g_0000000141DCF25F && !g_0000000141DDF000[12])
        sub_0000000140090750(12, 0);
}
