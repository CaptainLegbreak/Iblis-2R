struct Unit
{
    int type;
    int classId;
    unsigned int id;
    unsigned int mode;
    unsigned char _unk0x10[0x114];
    unsigned int flags;
    unsigned int secondaryFlags;
    unsigned char _unk0x12C[0x91];
    unsigned char tableIndex;
};

struct Game
{
    unsigned char _unk0x00[0x106];
    unsigned char tableIndex;
};

struct MonsterStats
{
    unsigned char _unk0x00[5];
    unsigned char flags;
};

struct MonsterRecord
{
    unsigned char _unk0x00[0x68];
    short speed;
};

MonsterRecord* sub_000000014006CAE0(unsigned char nTableIndex, int nClassId);   // 0x000000014006CAE0
MonsterStats* sub_000000014006CB50(unsigned char nTableIndex, int nClassId);   // 0x000000014006CB50
bool sub_0000000140284120(Unit* pUnit, bool a2, bool a3, bool a4, bool a5);   // 0x0000000140284120
int sub_0000000140294290(void* pUnit, int nFlag);   // 0x0000000140294290
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

static inline int UNITS_IsDead(Unit* pUnit)
{
    if (pUnit->flags & 0x10000)
        return 1;
    switch (pUnit->type)
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 0x11;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 0x0C;
    default:
        return (pUnit->secondaryFlags & 0x4000000) != 0;
    }
}

// 0x000000014045A750
int sub_000000014045A750(Game* pGame, Unit* pUnit, Unit* pTarget)
{
    if (!pTarget || pTarget->type != 1)
        return 0;

    MonsterStats* pStats = sub_000000014006CB50(pGame->tableIndex, pTarget->classId);
    int nFlag = pStats ? pStats->flags & 1 : 0;
    if (!nFlag)
        return 0;

    if (!UNITS_IsDead(pTarget))
        return 0;

    if (!sub_0000000140294290(pTarget, 0))
        return 0;

    MonsterRecord* pRecord = sub_000000014006CAE0(pTarget->tableIndex, (short)pTarget->classId);
    if (!pRecord->speed)
        return 0;

    if (!sub_0000000140284120(pTarget, true, true, true, true))
        return 0;

    return 1;
}
