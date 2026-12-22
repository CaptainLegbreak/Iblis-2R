struct Unit;
Unit* sub_0000000140073B10(int nId); // 0x0000000140073B10
int sub_00000001400744E0(Unit* pUnit);   // 0x00000001400744E0
int sub_0000000140077F70(Unit* pUnit);   // 0x0000000140077F70

struct HitEvent_1400D6FE0
{
    Unit* pAttacker;                        // 0x00
    Unit* pDefender;                        // 0x08
    bool bValid;                            // 0x10
    float fDamage;                          // 0x14
    unsigned int nType;                     // 0x18
    int nSkill;                             // 0x1C
};

struct Feedback_1400D6FE0
{
    char pad0000[0x1378];
    bool bMuted;                            // 0x1378

    void sub_00000001400D7F50(int nPlayer, int nKind, int nValue);   // 0x00000001400D7F50
    void sub_00000001400D6FE0(const HitEvent_1400D6FE0* pEvent);
};

// Hit types 0, 10, 11 and 13.
inline bool IsQuietHit_1400D6FE0(unsigned int nType)
{
    switch (nType)
    {
    case 0:
    case 10:
    case 11:
    case 13:
        return true;
    }
    return false;
}

// Picks the feedback for a hit involving the local player: 1 when the player hits (except with skill 0x50, and
// not for hit types 0, 10, 11 and 13 unless muted), 2 for a heavy hit taken (a quarter or more), 3 for a hit
// taken at 50 or less, else 0; then passes it on for that player.
// 0x00000001400D6FE0
void Feedback_1400D6FE0::sub_00000001400D6FE0(const HitEvent_1400D6FE0* pEvent)
{
    if (!pEvent->bValid)
        return;
    Unit* pAttacker = pEvent->pAttacker;
    Unit* pDefender = pEvent->pDefender;
    float fDamage = pEvent->fDamage;
    unsigned int nType = pEvent->nType;
    int nSkill = pEvent->nSkill;
    if (!pAttacker || !pDefender)
        return;
    int nPlayer = sub_00000001400744E0(pAttacker);
    if (nPlayer == -1)
    {
        nPlayer = sub_00000001400744E0(pDefender);
        if (nPlayer == -1)
            return;
    }
    Unit* pPlayer = sub_0000000140073B10(nPlayer);
    int nKind = 0;
    if (pAttacker == pPlayer)
    {
        if (!bMuted)
        {
            switch (nType)
            {
            case 0:
            case 10:
            case 11:
            case 13:
                goto defender;
            }
        }
        nKind = nSkill != 0x50;
    }
    else
    {
defender:
        if (pDefender == pPlayer)
        {
            if (fDamage >= 0.25f)
                nKind = 2;
            else if (sub_0000000140077F70(pDefender) <= 50)
                nKind = 3;
        }
    }
    sub_00000001400D7F50(nPlayer, nKind, -1);
}
