exec(open('/home/claude/gen/b25.py').read().split("for v in ('1413529D0'")[0])
# --- 1401C5560
s=rd('140201AB0')
i=s.index('// 0x140201AB0')
s=s[:i]+'''extern struct Slot_1401C5560 { struct Tables_1401C5560 { char unk0x0000[0x1160]; int nMissiles; }* pTables; void* pOther; } g_aDataTables[4];   // 0x0000000141E14C40
// iblis: differs only the missile count is used here

// 0x00000001401C5560
int sub_00000001401C5560(Unit* pUnit, int nSkill, int nLevel)
{
    const unsigned char nVersion = Version(pUnit);
    Record_1401B7560* pRecord = sub_000000014006CD90(nVersion, nSkill);
    if (!pRecord)
        return 0;
    const int nMissile = pRecord->missileB;
    if (nMissile < 0)
        return 0;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (nMissile >= g_aDataTables[nVersion].pTables->nMissiles)
        return 0;
    int nX, nY;
    if (!sub_00000001401B7730(pUnit, &nX, &nY))
        return 0;
    if (pUnit)
        pUnit->flags |= 0x40;
    const int nRange = Evaluate(nVersion, pUnit, pRecord->rangeCalc, nSkill, nLevel);
    D2MissileStrc tParams = {};
    tParams.flags = 1;
    tParams.owner = reinterpret_cast<D2UnitStrc*>(pUnit);
    tParams.x = nX;
    tParams.y = nY;
    tParams.skill = nSkill;
    tParams.level = nLevel;
    tParams.missile = 0xBF;
    Unit* pMissile = reinterpret_cast<Unit*>(sub_00000001401316E0(&tParams, 0));
    if (pMissile)
    {
        Stream(pMissile, nMissile);
        Range(pMissile, static_cast<short>(nRange));
    }
    return 1;
}
'''
out('1401C5560',s)
# --- 140980C50
s=tw('14053A380','140980C50')
i=s.index('// A pointer pair'); j=s.index('struct Vec3_'); k=s.index('struct Entry_'); l=s.index('struct Array_')
s=s[:i]+'''// A list that is handed over on move.
struct List_140980C50
{
    void* pFirst;
    void* pLast;
    void* pEnd;

    List_140980C50(List_140980C50&& tFrom) : pFirst(nullptr), pLast(nullptr), pEnd(nullptr)
    {
        pFirst = tFrom.pFirst;
        pLast = tFrom.pLast;
        pEnd = tFrom.pEnd;
        tFrom.pFirst = nullptr;
        tFrom.pLast = nullptr;
        tFrom.pEnd = nullptr;
    }
};
'''+s[j:k]+'''struct Entry_140980C50
{
    List_140980C50 tList;                   // 0x00
    Vec3_140980C50 tValue;                  // 0x18
};
'''+s[l:]
out('140980C50',s)
# --- 1404D5600
s=tw('140D37690','1404D5600')
i=s.index('struct JoinResult_'); 
b=s[i:]
b=b.replace('''        g_0000000141D67339 = 2;
        g_0000000141D706AC = 1;
        g_0000000141EF6943 = true;
        g_0000000141EDADCF = true;
        g_0000000141EC1668 = 1;
''','''        sub_0000000140C062C0()->bUnk51641A = false;
        g_0000000141D67339 = 2;
        g_0000000141D706AC = 1;
        g_0000000141EF6943 = true;
        g_0000000141EDADCF = true;
        g_0000000141EC1668 = 0;
''')
s=s[:i]+'''struct Registry_140C062C0
{
    char unk0x000000[0x51641A];
    bool bUnk51641A;                        // 0x51641A
};
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0

'''+b
out('1404D5600',s)
# --- 14134B330
s=tw('14134B200','14134B330')
i=s.index('// Unless the worker is stopped')
s=s[:i]+'''// Hands the worker the context and drains its queue, unless the worker is stopped and doesn't take late work.
// 0x000000014134B330
void sub_000000014134B330(Owner_14134B330* pOwner)
{
    if (IsEmpty_14134B330(pOwner->pPending))
        return;
    Worker_14134B330* pWorker = pOwner->pWorker;
    AcquireSRWLockExclusive(&pWorker->tLock);
    bool bStopped = pWorker->bStopped;
    ReleaseSRWLockExclusive(&pWorker->tLock);
    if (bStopped && !pOwner->pWorker->bTakesLateWork)
        return;
    sub_0000000141345930(pWorker, 0, pOwner->pContext);
    for (;;)
    {
        unsigned long long nValue;
        if (!Known_141346940::sub_0000000141346940((Known_141346940::Queue_1346940*)&pWorker->tQueue, (unsigned long long*)&nValue))
            break;
    }
}
'''
s=s.replace('    char _unk0x70[0x2B1 - 0x70];\n','    char _unk0x70[0x2B0 - 0x70];\n    bool bTakesLateWork;            // 0x2B0\n')
out('14134B330',s)
# --- 140C2EA70
s=tw('140C2EBE0','140C2EA70')
s=s.replace('''    T tValue;
    bool bHasValue;
''','''    T tValue;
    bool bHasValue;

    Optional_140C2EA70() : bHasValue(false) {}
''')
s=s.replace('''    unsigned char aBuffer[0x10];            // 0x18
''','''    unsigned char aBuffer[0x10];            // 0x18

    String_140C2EA70()
    {
        nSize = 0;
        nCapacity = 0x800000000000000Fll;
        pData = (char*)aBuffer;
        aBuffer[0] = 0;
    }
''').replace('''    unsigned char aData[0x30];
''','''    unsigned char aData[0x28];
    bool bHasValue;                         // 0x28

    Text_140C2EA70() : bHasValue(false) {}
''')
i=s.index('// Move assignment.')
body=s[i:]
i2=body.index('{'); 
s=s[:i]+'''inline '''+body[body.index('Settings_140C2EA70& Settings'):].replace('    DroppedBuffer_140C2EA70(3);\n','')+'''
// Move constructor: an empty record that then takes the other one over.
// 0x0000000140C2EA70
Settings_140C2EA70::Settings_140C2EA70(Settings_140C2EA70&& tOther) : nE0(0), bE8(false), bE9(false)
{
    *this = static_cast<Settings_140C2EA70&&>(tOther);
}
'''
s=s.replace('    Settings_140C2EA70& operator=(Settings_140C2EA70&& tOther);\n','    Settings_140C2EA70(Settings_140C2EA70&& tOther);\n    Settings_140C2EA70& operator=(Settings_140C2EA70&& tOther);\n')
i=s.index('// non-original: stands for'); j=s.index('inline Settings_140C2EA70& Settings')
db=s[i:j]
out('140C2EA70',s[:i]+s[j:]); out('140C2EA70',s.replace('{\n    *this = static_cast','{\n    DroppedBuffer_140C2EA70(3);\n    *this = static_cast'),'b')
# --- 140BCE330
s=tw('140BCE1B0','140BCE330')
i=s.index('    bool bOverflow = false;')
s=s[:i]+'''    bool bOverflow = false;
    long long nValue = 0;
    for (;;)
    {
        unsigned int nDigit = DigitValue(c);
        if (nDigit >= (unsigned int)nBase)
            break;
        const long long nOld = nValue;
        nValue = nValue * (unsigned int)nBase + nDigit;
        if (nValue < nOld)
            bOverflow = true;
        c = *szText++;
    }
    if (ppEnd)
        *ppEnd = szText - 1;
    if (bOverflow)
    {
        const long long nOld = nValue;
        nValue = 0x7FFFFFFFFFFFFFFFll + (cSign == '-');
        if (nOld == nValue)
            bOverflow = false;
    }
    if (pOverflow)
        *pOverflow = bOverflow;
    if (cSign == '-' && !bOverflow)
        nValue = -nValue;
    return nValue;
}
'''
s=s.replace('unsigned short sub_','long long sub_').replace('// strtoul for 16-bit values:','// strtoll:').replace('An overflow gives 0xFFFF and sets','An overflow gives the largest value and sets')
out('140BCE330',s)
# --- 140421180
s=rd('140388090')
i=s.index('int sub_0000000140387520'); s=s[:i].rstrip()+'''

int sub_00000001404205C0(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001404205C0
int sub_00000001404206B0(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001404206B0

inline void SetState_140421180(D2QuestDataStrc* pQuest, uint8_t nState)
{
    pQuest->nStatusFlags = 0;
    pQuest->nState = nState;
    SUNIT_IterateUnitsOfType(pQuest->pGame, 0, nullptr, reinterpret_cast<SUNIT_IterateCallback>(sub_00000001404205C0));
}

// The quest's "changed level" callback: going to level 8 starts the quest or its next step, coming from the town
// gives it to a player who doesn't have it yet.
// 0x0000000140421180
void sub_0000000140421180(D2QuestDataStrc* pQuest, D2QuestArgStrc* pArgs)
{
    if (pArgs->nNewLevel == 8)
    {
        if (!pQuest->bNotIntro)
            return;
        bool bStarted = false;
        if (pQuest->nInitNo == 1 || pQuest->nInitNo == 2)
        {
            QUESTS_StateDebug(pQuest, 3);
            bStarted = true;
        }
        pQuest->bEntered = true;
        if (pQuest->nState < 2)
        {
            SetState_140421180(pQuest, 2);
            pQuest->pfCallback = nullptr;
        }
        else if (!bStarted)
            return;
        SUNIT_IterateUnitsOfType(pQuest->pGame, 0, nullptr, reinterpret_cast<SUNIT_IterateCallback>(sub_00000001404206B0));
        return;
    }
    if (pArgs->nOldLevel == 1)
    {
        sub_000000014036AF00(pQuest, pArgs);
        if (pQuest->nInitNo != 2)
            return;
        D2BitBufferStrc* pFlags = sub_000000014030DF30(pArgs->pGame, pArgs->pPlayer);
        const int nQuest = pQuest->nQuest;
        D2_ASSERT(pFlags);
        if (QUESTRECORD_GetQuestState(pFlags, nQuest, 0) == 1 || QUESTRECORD_GetQuestState(pFlags, nQuest, 1) == 1)
            return;
        QUESTS_StateDebug(pQuest, 3);
        SUNIT_IterateUnitsOfType(pQuest->pGame, 0, nullptr, reinterpret_cast<SUNIT_IterateCallback>(sub_00000001404206B0));
        if (pQuest->nState == 1)
            return;
        SetState_140421180(pQuest, 1);
        pQuest->pfCallback = nullptr;
    }
}
'''
s=s.replace('    char unk0x1D[0xC8-0x1D];\n    int nKilledWussies;\n    char unkCC[0x1E8-0xCC];\n','    char unk0x1D[0xA5 - 0x1D];\n    bool bEntered;                          // 0xA5\n    char unk0xA6[0x1E8 - 0xA6];\n')
out('140421180',s)
