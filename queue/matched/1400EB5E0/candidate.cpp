// Settles what a skill used from the given place is aimed at. A target that is no longer valid is replaced by its
// position, a position under the player is moved to the spot in front of the player, and when asked for, the nearest
// fitting unit or free spot is looked up as the skill's record says. Returns the target unit, or null for a position.
struct DynamicPath { unsigned short nOffsetX, x, nOffsetY, y; };
struct StaticPath { char pad00[0x10]; int x, y; };
struct D2UnitStrc_1400EB5E0
{
    int type;                       // 0x000
    int classId;                    // 0x004
    int id;                         // 0x008
    int mode;                       // 0x00C
    char pad010[0x28];
    union                           // 0x038
    {
        DynamicPath* path;
        StaticPath* stationary;
    };
    char pad040[0xE4];
    unsigned int flags;             // 0x124
    unsigned int flags2;            // 0x128
};
struct Record_14018CDE0
{
    char pad00[0x26];
    unsigned char nAimFlags;        // 0x26
    unsigned char nDeadFlags;       // 0x27
};
struct Holder_14018CDE0
{
    Record_14018CDE0* pRecord;      // 0x00
};
struct Settings_077F30
{
    char pad00[0x5C];
    unsigned char n5C;              // 0x5C
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448

D2UnitStrc_1400EB5E0* sub_000000014006B290(int nPlace);   // 0x000000014006B290
// iblis: differs the parameters the caller really passes, and types of this unit
void sub_00000001400E9A00(int nPlace, D2UnitStrc_1400EB5E0* pTarget);   // 0x00000001400E9A00
void sub_0000000140180980(D2UnitStrc_1400EB5E0*, int*, int*);   // 0x0000000140180980
// iblis: differs the parameters the caller really passes, and types of this unit
int sub_000000014023C840(D2UnitStrc_1400EB5E0* pUnit);   // 0x000000014023C840
// iblis: differs the parameters the caller really passes, and types of this unit
int sub_000000014018CDE0(int* pState, Holder_14018CDE0* pHolder);   // 0x000000014018CDE0
D2UnitStrc_1400EB5E0* SELECT_FindSkillTarget(unsigned char bController, Holder_14018CDE0* pSkill, D2UnitStrc_1400EB5E0* pTarget, int* pX, int* pY, Record_14018CDE0* pRecord);   // 0x00000001400EAEF0
D2UnitStrc_1400EB5E0* sub_00000001400EB1F0(unsigned char bController, D2UnitStrc_1400EB5E0* pPlayer, Record_14018CDE0* pRecord);   // 0x00000001400EB1F0
D2UnitStrc_1400EB5E0* sub_00000001400EB4A0(D2UnitStrc_1400EB5E0* pUnit, int* pX, int* pY);   // 0x00000001400EB4A0
// iblis: differs the parameters the caller really passes, and types of this unit

inline int X(D2UnitStrc_1400EB5E0* u) { switch (u->type) { case 2: case 4: case 5: return u->stationary->x; } if (u->path) return u->path->x; return 0; }
inline int Y(D2UnitStrc_1400EB5E0* u) { switch (u->type) { case 2: case 4: case 5: return u->stationary->y; } if (u->path) return u->path->y; return 0; }

inline Record_14018CDE0* GetRecord(Holder_14018CDE0* pSkill)
{
    if (!pSkill)
        return nullptr;
    return pSkill->pRecord;
}

inline int UNITS_GetType(D2UnitStrc_1400EB5E0* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->type;
}
inline int UNITS_GetMode(D2UnitStrc_1400EB5E0* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->mode;
}

inline bool IsPlayerDead(D2UnitStrc_1400EB5E0* pUnit)
{
    if (!pUnit)
        return true;
    if (pUnit->flags & 0x10000)
        return true;
    return pUnit->mode == 0 || pUnit->mode == 0x11;
}

inline bool IsDead(D2UnitStrc_1400EB5E0* pUnit)
{
    if (!pUnit)
        return true;
    if (pUnit->flags & 0x10000)
        return true;
    switch (pUnit->type)
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 0x11;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 0xC;
    }
    if (pUnit->flags2 & 0x4000000)
        return true;
    return false;
}

// 0x00000001400EB5E0
D2UnitStrc_1400EB5E0* sub_00000001400EB5E0(int nPlace, Holder_14018CDE0* pSkill, D2UnitStrc_1400EB5E0* pTarget, int* pX, int* pY, int nFlags, int bSearch)
{
    Record_14018CDE0* pRecord = GetRecord(pSkill);
    D2UnitStrc_1400EB5E0* pPlayer = sub_000000014006B290(nPlace);
    if (pTarget)
    {
        if (!UNITS_GetType(pTarget) && IsPlayerDead(pTarget))
            return pTarget;
        if (!(pRecord->nDeadFlags & 1) && IsDead(pTarget))
        {
            sub_00000001400E9A00(nPlace, nullptr);
            *pX = X(pTarget);
            *pY = Y(pTarget);
            pTarget = nullptr;
        }
    }
    if (!pTarget && *pX == X(pPlayer) && *pY == Y(pPlayer))
        sub_0000000140180980(pPlayer, pX, pY);
    if (sub_000000014023C840(pPlayer) && (nFlags & 0x429) == 9)
        return pTarget;
    if (sub_000000014018CDE0(reinterpret_cast<int*>(pPlayer), pSkill))
        return pTarget;
    if (!bSearch)
        return pTarget;
    if (pRecord->nAimFlags & 0x40)
        return SELECT_FindSkillTarget(g_0000000141D22448->n5C, pSkill, pTarget, pX, pY, pRecord);
    if (!pTarget && pRecord->nAimFlags & 0x20)
        return sub_00000001400EB1F0(g_0000000141D22448->n5C, pPlayer, pRecord);
    if (pRecord->nAimFlags & 0x80)
        return sub_00000001400EB4A0(pTarget, pX, pY);
    return pTarget;
}
