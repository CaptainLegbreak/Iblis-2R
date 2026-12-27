struct Unit;
Unit* sub_000000014006B290(unsigned int nPlace);   // 0x000000014006B290

struct Settings_077F30
{
    char pad00[8];
    int n08;                                // 0x08
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448

struct Player_1400BF550
{
    char pad00[0x20];
    bool b20;                               // 0x20
    int nSkillId;                           // 0x24
    char pad28[0x48 - 0x28];
    int nStartTime;                         // 0x48
    int nState;                             // 0x4C
    char pad50[0xB8 - 0x50];
};
struct Entry_1400BF550
{
    int nAimMode;                           // 0x00
    char pad04[0x18 - 0x04];
    bool b18;                               // 0x18
    bool b19;                               // 0x19
    char pad1A[0x24 - 0x1A];
    int nChargeTime;                        // 0x24
    char pad28[0x78 - 0x28];
};
struct Vector_1400BF550
{
    Entry_1400BF550* m_data;
    unsigned long long m_size;
    Entry_1400BF550& operator[](unsigned long long n) { return m_data[n]; }
};
struct Owner_1400D5AD0
{
    char pad0000[0xD28];
    Player_1400BF550 aPlayers[8];           // 0x0D28
    char pad12E8[0x1610 - 0x12E8];
    Vector_1400BF550 pSkills;               // 0x1610
};

extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern char g_0000000141DCF2EF;   // 0x0000000141DCF2EF
extern int g_0000000141DD231C;   // 0x0000000141DD231C
extern int g_0000000141DD2398;   // 0x0000000141DD2398
extern int g_0000000141DD2374;   // 0x0000000141DD2374
struct SlotFlag_0000000141D22FE1_1400BF550
{
    bool bSet;                              // 0x00
    char pad01[15];
};
extern SlotFlag_0000000141D22FE1_1400BF550 g_0000000141D22FE1[];   // 0x0000000141D22FE1
// iblis: differs the parameters the caller really passes, and types of this unit

struct Held_14012D630
{
    bool bFirst;                            // 0x00
    bool bSecond;                           // 0x01
};
int sub_00000001400DBBC0(Unit* pUnit, int nEvent, int nX, int nY, Held_14012D630 tHeld);   // 0x00000001400DBBC0
// iblis: differs the parameters the caller really passes, and types of this unit
inline Held_14012D630 GetHeld_14012D630()
{
    Held_14012D630 tHeld = {};
    if (g_0000000141DD231C)
        tHeld.bSecond = true;
    if (g_0000000141DD2398 && (g_0000000141DCF25F || !g_0000000141DCF2EF))
        tHeld.bSecond = true;
    if (g_0000000141DD2374)
        tHeld.bFirst = true;
    return tHeld;
}

void sub_00000001400C2270(Owner_1400D5AD0* pOwner, int nValue, Unit* pUnit);   // 0x00000001400C2270
void sub_00000001400BF8F0(Owner_1400D5AD0* pOwner, unsigned int nPlayer, bool* pResult);   // 0x00000001400BF8F0
void sub_00000001400D5340(Owner_1400D5AD0* pOwner, Unit* pUnit, bool bAim, float* pX, float* pY);   // 0x00000001400D5340
void sub_00000001400E98D0(unsigned int nIndex);   // 0x00000001400E98D0

inline int Max(int a, int b) { return a > b ? a : b; }
// How long the player's skill has been held beyond its own charge time.
inline int GetHeldTime(Owner_1400D5AD0* pOwner, Player_1400BF550* pPlayer)
{
    if (!pPlayer->nStartTime)
        return 0;
    Entry_1400BF550& tEntry = pOwner->pSkills[pPlayer->nSkillId];
    int nTime = g_0000000141D22448->n08 - pPlayer->nStartTime;
    if (tEntry.nChargeTime > 0)
        nTime = Max(nTime - tEntry.nChargeTime, 0);
    return nTime;
}
inline bool IsMovingSkill(int nSkillId)
{
    return nSkillId == 0x165 || nSkillId == 0x166 || nSkillId == 0x172;
}

// Keeps a held controller skill going, by the way the skill is aimed: a free target is followed, a charged one is
// marked as ready, and any other sends the held-button event at the place aimed at.
// 0x00000001400BF550
void sub_00000001400BF550(Owner_1400D5AD0* pOwner, unsigned int nPlayer, int nValue)
{
    Player_1400BF550* pPlayer = &pOwner->aPlayers[nPlayer];
    Unit* pUnit = sub_000000014006B290(nPlayer);
    if (!pUnit)
        return;
    int nAimMode = 0;
    if (g_0000000141DCF25F)
        nAimMode = pOwner->pSkills[pPlayer->nSkillId].nAimMode;
    switch (nAimMode)
    {
    case 2:
        sub_00000001400C2270(pOwner, nValue, pUnit);
        break;
    case 0:
    {
        float fX = 0.0f;
        float fY = 0.0f;
        Held_14012D630 tHeld = GetHeld_14012D630();
        sub_00000001400BF8F0(pOwner, nPlayer, &tHeld.bFirst);
        sub_00000001400D5340(pOwner, pUnit, true, &fX, &fY);
        if (g_0000000141DCF25F && (pOwner->pSkills[pPlayer->nSkillId].b18 || pOwner->pSkills[pPlayer->nSkillId].b19))
        {
            g_0000000141D22FE1[nPlayer].bSet = false;
            sub_00000001400E98D0(nPlayer);
        }
        int nEvent = pPlayer->b20 ? 8 : 10;
        if (!g_0000000141DCF25F)
            nEvent = pPlayer->b20 ? 15 : 17;
        if (IsMovingSkill(pPlayer->nSkillId))
        {
            if (!tHeld.bFirst)
                sub_00000001400DBBC0(pUnit, nEvent, (int)fX, (int)fY, tHeld);
        }
        else
        {
            sub_00000001400DBBC0(pUnit, nEvent, (int)fX, (int)fY, tHeld);
        }
        break;
    }
    case 5:
        if (GetHeldTime(pOwner, pPlayer) > 0 && !pPlayer->nState)
            pPlayer->nState = 3;
        break;
    }
}
