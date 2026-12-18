// 0x000000014051E830  Source/D2Game/Skills/SkillWar.cpp
// Classic stat and result-flag names are from D2MOO (MIT); layouts shown below are x64.
struct D2UnitStrc;
struct D2StatListStrc;

struct D2GameStrc
{
    unsigned char opaque_000[0x106];
    unsigned char nDataContext;
    unsigned char opaque_107[0x69];
    int nGameFrame;
};

struct D2DamageStrc
{
    unsigned int dwHitFlags;
    unsigned short wResultFlags;
    unsigned char opaque_006[0x11A];
    unsigned long long unk120;
    unsigned int unk128;
    unsigned char opaque_12C[4];
    void* unk130;
    unsigned char opaque_138[0x11];
    bool unk149;
    unsigned char opaque_14A[2];
    unsigned int unk14C;
    unsigned char opaque_150[0x30];
};

struct D2WarlockDamagePayload
{
    D2UnitStrc* pSource;
    const D2DamageStrc* pDamage;
    int nState;
    int nCastId;
    float fDamageMultiplier;
};

struct D2WarlockDamageContext
{
    D2GameStrc* pGame;
    unsigned char opaque_008[0x10];
    const D2WarlockDamagePayload* pPayload;
};

static_assert(sizeof(D2DamageStrc) == 0x180, "Size of the local damage record");

enum
{
    STAT_UNSENTPARAM1 = 84,
    STAT_SHORTPARAM1 = 355,
    DAMAGERESULTFLAG_32 = 0x20,
};

D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc*, int);                 // 0x00000001402F5940
void STATLIST_SetStatIfListIsValid(unsigned char nDataSet, D2StatListStrc* pStatList, int nStatId, int nValue, unsigned short nLayer);   // 0x00000001402F7C00
// iblis: differs the callers pass the data set first (ecx is the byte), as the verified callers declare it (0x14051DE30)
int STATES_CheckState(D2UnitStrc*, int);                                              // 0x00000001403351B0
int sub_000000014034F5A0(D2UnitStrc*);                                                // 0x000000014034F5A0
void sub_00000001404494B0(D2DamageStrc*, const D2DamageStrc*);                         // 0x00000001404494B0
void sub_00000001404496E0(D2DamageStrc*);                                              // 0x00000001404496E0
void sub_0000000140449E50(D2DamageStrc*, float);                                       // 0x0000000140449E50
void sub_0000000140449EE0(D2DamageStrc*);                                              // 0x0000000140449EE0
void SUNITDMG_ExecuteMissileDamage(D2GameStrc*, D2UnitStrc*, D2UnitStrc*, D2DamageStrc*);       // 0x000000014044A9B0
void SUNITDMG_ExecuteEvents(D2GameStrc*, D2UnitStrc*, D2UnitStrc*, int, D2DamageStrc*);  // 0x000000014044CE80
int sub_000000014048E460(D2GameStrc*, D2UnitStrc*, D2UnitStrc*);                        // 0x000000014048E460
unsigned short sub_000000014051EDE0(unsigned char, D2StatListStrc*, int, int);          // 0x000000014051EDE0

// 0x000000014051E830
int sub_000000014051E830(D2WarlockDamageContext* pContext, D2UnitStrc* pTarget)
{
    const D2WarlockDamagePayload* const pPayload = pContext->pPayload;
    if (!STATES_CheckState(pTarget, pPayload->nState)
        || !sub_000000014034F5A0(pTarget)
        || !sub_000000014048E460(pContext->pGame, pPayload->pSource, pTarget))
        return 0;

    D2StatListStrc* const pStatList = STATLIST_GetStatListFromUnitAndState(pTarget, pPayload->nState);
    if (!pStatList)
        return 0;

    const unsigned short nLayer = sub_000000014051EDE0(pContext->pGame->nDataContext,
        pStatList, pContext->pGame->nGameFrame, pPayload->nCastId);
    if (!nLayer)
        return 0;

    STATLIST_SetStatIfListIsValid(pContext->pGame->nDataContext, pStatList,
        STAT_UNSENTPARAM1, pContext->pGame->nGameFrame, 0);
    STATLIST_SetStatIfListIsValid(pContext->pGame->nDataContext, pStatList,
        STAT_SHORTPARAM1, nLayer, 0);
    STATLIST_SetStatIfListIsValid(pContext->pGame->nDataContext, pStatList,
        STAT_UNSENTPARAM1, pPayload->nCastId, nLayer);

    D2DamageStrc damage;
    sub_00000001404494B0(&damage, pPayload->pDamage);
    damage.wResultFlags |= DAMAGERESULTFLAG_32;
    damage.unk130 = nullptr;
    sub_0000000140449EE0(&damage);
    damage.unk149 = false;
    damage.unk14C = 0;
    damage.unk120 = 0;
    damage.unk128 = 0;
    sub_0000000140449E50(&damage, pPayload->fDamageMultiplier);

    SUNITDMG_ExecuteEvents(pContext->pGame, pPayload->pSource, pTarget, 1, &damage);
    SUNITDMG_ExecuteMissileDamage(pContext->pGame, pPayload->pSource, pTarget, &damage);
    sub_00000001404496E0(&damage);
    return 1;
}
