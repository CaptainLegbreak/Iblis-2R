// 0x00000001402B6750  D2Client\src\Skills\SkillsWar.cpp
// D2R-only (Warlock, client side). Queues a visual event for the unit (white, coin-flip variant) on the client
// manager's list at +0x288, then hands over to the shared client start routine.

struct D2UnitStrc;

struct D2SeedStrc
{
    unsigned int nLowSeed;                             // +0x00
    unsigned int nHighSeed;                            // +0x04
};

struct D2BindDemonSkillEntry
{
    D2UnitStrc* pUnit;                               // +0x00
    int nSkillId;                                    // +0x08
    int nVariant;                                    // +0x0C
    int n10 = -1;                                    // +0x10
    bool b14;                                        // +0x14
};

struct D2SkillsManager
{
    char _unk0x00[0x288];
    char tList288[0x60];                             // +0x288
};


D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit);   // 0x000000014034A1E0
D2SkillsManager* sub_0000000140362360();   // 0x0000000140362360
void sub_0000000140221420(void* pList, const D2BindDemonSkillEntry* pEntry);   // 0x0000000140221420
int sub_0000000140230390_Start(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140230390

static __forceinline unsigned int RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long nSeed = pSeed->nHighSeed + 0x6ac690c5ull * pSeed->nLowSeed;
    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);
    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);
    return static_cast<unsigned int>(nSeed);
}

// 0x00000001402B6750
int sub_00000001402B6750_ClientStart(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    {
        D2BindDemonSkillEntry tEvent;
        tEvent.pUnit = pUnit;
        tEvent.nSkillId = nSkillId;
        tEvent.nVariant = RollRandomNumber(UNITS_GetSeed(pUnit)) % 2;
        tEvent.b14 = true;
        sub_0000000140221420(sub_0000000140362360()->tList288, &tEvent);
    }
    return sub_0000000140230390_Start(pUnit, nSkillId, nSkillLevel);
}
