import os
VA=os.environ['VA_']; LIMIT=2500
if VA=='140493E10':
    s=open('/home/claude/iblis-2r/queue/attempted/140493E10/best.cpp').read()
    i=s.index('inline int GetClassId_140493E10'); HEAD=s[:i].replace('struct Entry_140493E10','struct Entry_140493E10',1)
    j=s.index('struct Source_140493E10'); k=s.index('// Looks up the target'); HEAD+=s[j:k]
    BODY='''inline int GetClassId_140493E10(Target_140493E10* pUnit)
{
@CI@
}
inline Entry_140493E10* FindBest_140493E10(Target_140493E10* pTarget, @IT@ nIndex)
{
@FB@
}
// Looks up the target's linked record; when it names an index, selects the target's best matching entry for it and
// stamps both with the source's next counter. Returns the record's mode below 16, otherwise 1.
// @VA@
int Do(Source_140493E10* pSource, Target_140493E10* pTarget)
{
    Linked_14006CB50* pLinked = sub_000000014006CB50(pSource->nVersion, GetClassId_140493E10(pTarget));
    if (!pLinked)
        return 1;

    const @IT2@ nIndex = pLinked->nIndex;
    if (nIndex && nIndex < Count_140493E10(DATATBLS_GetDataTables(pSource->nVersion)))
    {
        D2_ASSERT(pTarget);
        Entry_140493E10* pBest = FindBest_140493E10(pTarget, nIndex);
        @SS@
        if (pTarget->pList)
            pTarget->pList->pSelected = pBest;
        pTarget->nStamp = pSource->nStamp;
    }

    if (pLinked->nMode < 0x10)
        return pLinked->nMode;
    return 1;
}
'''
    L='''            if (*pEntry->pRecord == nIndex && !pEntry->nDisabled)
            {
                if (!pBest)
                    pBest = pEntry;
                else if (pEntry->nSlot == -1)
                    pBest = pEntry;
                else if (pBest->nSlot != -1 && pEntry->nOrder > pBest->nOrder)
                    pBest = pEntry;
            }
'''
    AX=dict(CI=['    return !pUnit ? -1 : pUnit->nClassId;','    if (!pUnit)\n        return -1;\n    return pUnit->nClassId;','    int nClassId;\n    if (!pUnit)\n        nClassId = -1;\n    else\n        nClassId = pUnit->nClassId;\n    return nClassId;'],IT=['int','unsigned short','unsigned int'],IT2=['unsigned short','int'],SS=['pSource->nStamp = pSource->nStamp == 0x7FFFFFFE ? 1 : pSource->nStamp + 1;','if (pSource->nStamp == 0x7FFFFFFE)\n            pSource->nStamp = 1;\n        else\n            ++pSource->nStamp;'],
     FB=['''    if (!pTarget->pList)
        return nullptr;
    Entry_140493E10* pEntry = pTarget->pList->pHead;
    if (!pEntry)
        return nullptr;
    Entry_140493E10* pBest = nullptr;
    for (; pEntry; pEntry = pEntry->pNext)
    {
'''+L.replace('            ','        ',1).replace('\n    ','\n')+'''    }
    return pBest;''','''    Entry_140493E10* pBest = nullptr;
    if (pTarget->pList)
    {
        for (Entry_140493E10* pEntry = pTarget->pList->pHead; pEntry; pEntry = pEntry->pNext)
        {
'''+L+'''        }
    }
    return pBest;''','''    if (!pTarget->pList)
        return nullptr;
    Entry_140493E10* pBest = nullptr;
    for (Entry_140493E10* pEntry = pTarget->pList->pHead; pEntry; pEntry = pEntry->pNext)
    {
'''+L.replace('            ','        ',1).replace('\n    ','\n')+'''    }
    return pBest;'''])
if VA=='1404B5D90':
    s=open('/home/claude/iblis-2r/queue/attempted/1404B5D90/best.cpp').read()
    i=s.index('inline unsigned int SEED_RollRandomNumber'); j=s.index('struct Unit_1404B5D90'); k=s.index('// 0x00000001404B5D90'); 
    HEAD=s[:i]+s[j:k].replace('typedef bool','typedef @HT@')
    k=HEAD.index('typedef @HT@'); T=HEAD[k:]; HEAD=HEAD[:k]
    BODY=T.replace('EventHandler_1404B5D90 const g_00000001417341C0[7]','EventHandler_1404B5D90 const g_00000001417341C0[7]')+'''inline unsigned int SEED_RollRandomNumber(Seed_1404B5D90* pSeed)
{
    unsigned long long nSeed = pSeed->nLowSeed * 1791398085ULL + pSeed->nHighSeed;
@ST@
    return static_cast<unsigned int>(nSeed);
}
inline int SEED_RollLimitedRandomNumber(Seed_1404B5D90* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
@LI@
}
// @VA@
@RT@ Do(void* pGame, Unit_1404B5D90* pUnit, Args_1404B5D90* pArgs)
{
@X@
}
'''
    AX=dict(HT=['bool','unsigned char'],RT=['bool','unsigned char'],BT=['bool','unsigned char'],ST=['    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);\n    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);','    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);\n    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);'],
     LI=['    if ((nMax - 1) & nMax)\n        return SEED_RollRandomNumber(pSeed) % static_cast<unsigned int>(nMax);\n    return SEED_RollRandomNumber(pSeed) & (nMax - 1);','    if (!(nMax & (nMax - 1)))\n        return SEED_RollRandomNumber(pSeed) & (nMax - 1);\n    return SEED_RollRandomNumber(pSeed) % static_cast<unsigned int>(nMax);'],
     X=['''    @BT@ bResult = 0;
    EventList_1404B5D90* pList = pArgs->pData->pEventList;
    if (pList)
    {
        D2_ASSERT(pUnit);
        if (static_cast<int>(SEED_RollRandomNumber(&pUnit->tSeed) % 100) < 66)
        {
            if (!pList->nCount)
                return 0;
            Event_1404B5D90* pEvent = &pList->pEvents[SEED_RollLimitedRandomNumber(&pUnit->tSeed, pList->nCount)];
            if (static_cast<unsigned int>(pEvent->nType) >= 7)
                return 0;
            if (g_00000001417341C0[pEvent->nType])
                bResult = g_00000001417341C0[pEvent->nType](pGame, pUnit, pArgs, pEvent);
        }
    }
    return bResult;''','''    EventList_1404B5D90* pList = pArgs->pData->pEventList;
    if (!pList)
        return 0;
    D2_ASSERT(pUnit);
    @BT@ bResult = 0;
    if (static_cast<int>(SEED_RollRandomNumber(&pUnit->tSeed) % 100) < 66)
    {
        if (!pList->nCount)
            return 0;
        Event_1404B5D90* pEvent = &pList->pEvents[SEED_RollLimitedRandomNumber(&pUnit->tSeed, pList->nCount)];
        if (static_cast<unsigned int>(pEvent->nType) >= 7)
            return 0;
        if (EventHandler_1404B5D90 pfnHandler = g_00000001417341C0[pEvent->nType])
            bResult = pfnHandler(pGame, pUnit, pArgs, pEvent);
    }
    return bResult;''','''    @BT@ bResult = 0;
    EventList_1404B5D90* pList = pArgs->pData->pEventList;
    if (pList)
    {
        D2_ASSERT(pUnit);
        if (static_cast<int>(SEED_RollRandomNumber(&pUnit->tSeed) % 100) < 66)
        {
            if (!pList->nCount)
                return 0;
            Event_1404B5D90* pEvent = &pList->pEvents[SEED_RollLimitedRandomNumber(&pUnit->tSeed, pList->nCount)];
            if (static_cast<unsigned int>(pEvent->nType) >= 7)
                return 0;
            if (g_00000001417341C0[pEvent->nType])
                bResult |= g_00000001417341C0[pEvent->nType](pGame, pUnit, pArgs, pEvent);
        }
    }
    return bResult;'''])
if VA=='1404B5D90':
    AX['HT']=['bool']; AX['RT']=['bool']; AX['BT']=['bool','unsigned char']; AX['X']=AX['X'][:1]
    BODY=BODY.replace('return bResult;\n}','return bResult;\n}')
    def U(a,op): return '''        @T@ n = pUnit->tSeed.nLowSeed * 1791398085ULL + pUnit->tSeed.nHighSeed;
        pUnit->tSeed.nLowSeed = static_cast<unsigned int>(n);
        pUnit->tSeed.nHighSeed = static_cast<unsigned int>(n >> 32);
        '''+op
    AX['T']=['unsigned long long']
    i=BODY.index('inline int SEED_RollLimited'); j=BODY.index('// @VA@'); BODY=BODY[:i]+'''inline @LT@ RollLimited(Unit_1404B5D90* pUnit, int nMax)
{
@LL@
}
'''+BODY[j:]
    del AX['LI']; AX['X']=[x.replace('SEED_RollLimitedRandomNumber(&pUnit->tSeed, pList->nCount)','RollLimited(pUnit, pList->nCount)') for x in AX['X']]
    AX['LT']=['int','unsigned int']
    P2=U(0,'return static_cast<unsigned int>(n) % nMax;'); PA=U(0,'return static_cast<unsigned int>(n) & (nMax - 1);')
    P3=U(0,'nR = static_cast<unsigned int>(n) % nMax;'); PB=U(0,'nR = static_cast<unsigned int>(n) & (nMax - 1);')
    C=['(nMax - 1) & nMax','nMax & (nMax - 1)']
    AX['LL']=['    if (nMax <= 0)\n        return 0;\n    if (@C@)\n    {\n'+P2+'\n    }\n    {\n'+PA+'\n    }',
     '    if (nMax > 0)\n    {\n    if (@C@)\n    {\n'+P2+'\n    }\n    {\n'+PA+'\n    }\n    }\n    return 0;',
     '    unsigned int nR = 0;\n    if (nMax > 0)\n    {\n    if (@C@)\n    {\n'+P3+'\n    }\n    else\n    {\n'+PB+'\n    }\n    }\n    return nR;',
     '    int nR = 0;\n    if (nMax > 0)\n    {\n    if (@C@)\n    {\n'+P3+'\n    }\n    else\n    {\n'+PB+'\n    }\n    }\n    return nR;',
     '    if (nMax <= 0)\n        return 0;\n    if (@C@)\n        return SEED_RollRandomNumber(&pUnit->tSeed) % static_cast<unsigned int>(nMax);\n    return SEED_RollRandomNumber(&pUnit->tSeed) & (nMax - 1);',
     '    if (nMax <= 0)\n        return 0;\n    if (@C@)\n    {\n'+P2.replace('% nMax','% static_cast<unsigned int>(nMax)')+'\n    }\n    return SEED_RollRandomNumber(&pUnit->tSeed) & (nMax - 1);',
     '    if (nMax <= 0)\n        return 0;\n    if (@C@)\n    return SEED_RollRandomNumber(&pUnit->tSeed) % nMax;\n    {\n'+PA+'\n    }']
    AX['C']=C
    # order of the sum
    AX['T']=['unsigned long long','__int64']
if VA=='1404B5D90':
    AX={k:v for k,v in AX.items()}; AX['LT']=['unsigned int']; AX['LL']=[AX['LL'][4]]; AX['C']=C[:1]; AX['T']=['unsigned long long']; AX['BT']=['bool']
    x=AX['X'][0].replace('>= 7','> 6')
    r='Event_1404B5D90* pEvent = &pList->pEvents[RollLimited(pUnit, pList->nCount)];'
    AX['X']=[x.replace(r,'int nIndex = RollLimited(pUnit, pList->nCount);\n            Event_1404B5D90* pEvent = &pList->pEvents[nIndex];'),x.replace(r,'Event_1404B5D90* pEvent = &pList->pEvents[static_cast<int>(RollLimited(pUnit, pList->nCount))];')]
if VA=='140493E10':
    AX={}
    BODY='''inline int GetClassId_140493E10(Target_140493E10* pUnit)
{
@CI@
}
inline int IdOf(Entry_140493E10* p) { @ID@ }
inline int OrderOf(Entry_140493E10* p) { return p->nOrder; }
inline Entry_140493E10* First(Target_140493E10* pTarget) { @FI@ }
inline Entry_140493E10* FindBest_140493E10(Target_140493E10* pTarget, int nIndex)
{
@FB@
}
inline void SetUsed(Source_140493E10* pSource, Target_140493E10* pTarget, Entry_140493E10* pBest)
{
@SS@
}
// @VA@
int Do(Source_140493E10* pSource, Target_140493E10* pTarget)
{
    Linked_14006CB50* pLinked = sub_000000014006CB50(pSource->nVersion, GetClassId_140493E10(pTarget));
    if (!pLinked)
        return 1;

    const unsigned short nIndex = pLinked->nIndex;
    if (nIndex && nIndex < Count_140493E10(DATATBLS_GetDataTables(pSource->nVersion)))
    {
        D2_ASSERT(pTarget);
        @US@
    }
    return pLinked->nMode < 0x10 ? pLinked->nMode : 1;
}
'''
    BO='''        if (@M@)
        {
            if (!pBest)
                pBest = pEntry;
            else if (pEntry->nSlot == -1)
                pBest = pEntry;
            else if (pBest->nSlot != -1@AND@)
                @BE@
        }
'''
    AX=dict(US=['SetUsed(pSource, pTarget, FindBest_140493E10(pTarget, nIndex));','Entry_140493E10* pBest = FindBest_140493E10(pTarget, nIndex);\n        SetUsed(pSource, pTarget, pBest);'],
     CI=['    if (pUnit)\n        return pUnit->nClassId;\n    return -1;','    int nId = -1;\n    if (pUnit)\n        nId = pUnit->nClassId;\n    return nId;'],
     ID=['return *p->pRecord;','if (p->pRecord)\n    return *p->pRecord;\n    return -1;'][:1],
     FI=['return pTarget->pList ? pTarget->pList->pHead : nullptr;','if (!pTarget->pList)\n        return nullptr;\n    return pTarget->pList->pHead;'],
     SS=['''    pSource->nStamp = pSource->nStamp == 0x7FFFFFFE ? 1 : pSource->nStamp + 1;
    const int nStamp = pSource->nStamp;
    if (pTarget->pList)
        pTarget->pList->pSelected = pBest;
    pTarget->nStamp = nStamp;''','''    pSource->nStamp = pSource->nStamp != 0x7FFFFFFE ? pSource->nStamp + 1 : 1;
    if (List_140493E10* pList = pTarget->pList)
        pList->pSelected = pBest;
    pTarget->nStamp = pSource->nStamp;'''],
     M=['IdOf(pEntry) == nIndex && !pEntry->nDisabled','*pEntry->pRecord == nIndex && !pEntry->nDisabled'],
     AND=['',' && pEntry->nOrder > pBest->nOrder'],
     BE=['pBest = pEntry->nOrder > pBest->nOrder ? pEntry : pBest;','pBest = OrderOf(pBest) < OrderOf(pEntry) ? pEntry : pBest;','pBest = pEntry->nOrder <= pBest->nOrder ? pBest : pEntry;'],
     FB=['''    Entry_140493E10* pBest = nullptr;
    for (Entry_140493E10* pEntry = First(pTarget); pEntry; pEntry = pEntry->pNext)
    {
'''+BO+'''    }
    return pBest;''','''    Entry_140493E10* pBest = nullptr;
    Entry_140493E10* pEntry = First(pTarget);
    while (pEntry)
    {
'''+BO+'''        pEntry = pEntry->pNext;
    }
    return pBest;''','''    Entry_140493E10* pBest = nullptr;
    Entry_140493E10* pEntry = First(pTarget);
    if (!pEntry)
        return nullptr;
    do
    {
'''+BO+'''        pEntry = pEntry->pNext;
    } while (pEntry);
    return pBest;'''])
if VA=='140493E10':
    BODY=BODY.replace('    return pLinked->nMode < 0x10 ? pLinked->nMode : 1;','@RR@')
    AX['RR']=['    if (pLinked->nMode < 0x10)\n        return pLinked->nMode;\n    return 1;']
    AX['CI']=['    return !pUnit ? -1 : pUnit->nClassId;','    if (!pUnit)\n        return -1;\n    return pUnit->nClassId;','    int nId = -1;\n    if (pUnit)\n        nId = pUnit->nClassId;\n    return nId;','    return pUnit ? pUnit->nClassId : -1;']
    AX['AND']=AX['AND'][1:]
if VA=='140493E10':
    BODY=BODY.replace('GetClassId_140493E10(pTarget));\n    if (!pLinked)','@CC@);\n    if (!pLinked)').replace('    Linked_14006CB50* pLinked = sub','@PRE@    Linked_14006CB50* pLinked = sub',1)
    AX['CC']=['!pTarget ? -1 : pTarget->nClassId','GetClassId_140493E10(pTarget)','nClassId','pTarget == nullptr ? -1 : pTarget->nClassId']
    AX['PRE']=['','    int nClassId = !pTarget ? -1 : pTarget->nClassId;\n']
    KEEP=lambda c:(c['CC']==2)==(c['PRE']==1)
    AX['CI']=AX['CI'][:2]; AX['US']=AX['US'][:1]
    AX['RR']+=['    unsigned char nMode = pLinked->nMode;\n    if (nMode < 0x10)\n        return nMode;\n    return 1;']
if VA=='140493E10':
    BODY=BODY.replace('inline int GetClassId_140493E10','inline unsigned int GetClassId_140493E10'); AX['CC']=['GetClassId_140493E10(pTarget)']; AX['PRE']=['']; KEEP=lambda c:1
    HEAD=HEAD
if VA=='140493E10':
    AX['CI']=AX['CI'][1:2]; AX['SS']=AX['SS'][:1]; AX['FI']=AX['FI'][:1]; AX['US']=['SetUsed(pSource, pTarget, FindBest_140493E10(pTarget, nIndex));','Entry_140493E10* pBest = FindBest_140493E10(pTarget, nIndex);\n        SetUsed(pSource, pTarget, pBest);']
    AX['ID']=['return *p->pRecord;','return p->pRecord ? *p->pRecord : 0;'][:1]
    AX['IT']=['int','unsigned int','short']
    AX['PT']=['int nIndex','unsigned short nIndex','unsigned int nIndex','const int& nIndex']
    BODY=BODY.replace('inline int IdOf','inline @IT@ IdOf').replace('FindBest_140493E10(Target_140493E10* pTarget, int nIndex)','FindBest_140493E10(Target_140493E10* pTarget, @PT@)')
    AX['M']=['IdOf(pEntry) == nIndex && !pEntry->nDisabled','nIndex == IdOf(pEntry) && !pEntry->nDisabled']
    base=AX['FB'][0]; bo=base[base.index('        if (@M@)'):base.index('    }\n    return pBest')]
    b1='''        if (IdOf(pEntry) != nIndex)
            continue;
        if (pEntry->nDisabled)
            continue;
        if (!pBest || pEntry->nSlot == -1)
        {
            pBest = pEntry;
            continue;
        }
        if (pBest->nSlot != -1 && pEntry->nOrder > pBest->nOrder)
            pBest = pEntry;
'''
    b2='''        if (@M@)
        {
            if (!pBest)
                pBest = pEntry;
            else if (IsOwn(pEntry))
                pBest = pEntry;
            else if (!IsOwn(pBest))
                pBest = Better(pBest, pEntry);
        }
'''
    b3='''        if (@M@)
        {
            if (!pBest)
            {
                pBest = pEntry;
            }
            else
            {
                const int nSlot = pEntry->nSlot;
                if (nSlot == -1)
                    pBest = pEntry;
                else if (pBest->nSlot != -1 && pBest->nOrder < pEntry->nOrder)
                    pBest = pEntry;
            }
        }
'''
    b4=bo.replace('else if (pBest->nSlot != -1@AND@)\n                @BE@','else if (pBest->nSlot == -1)\n                ;\n            else if (pEntry->nOrder > pBest->nOrder)\n                pBest = pEntry;')
    BODY=BODY.replace('inline Entry_140493E10* First','inline bool IsOwn(Entry_140493E10* p) { return p->nSlot == -1; }\ninline Entry_140493E10* Better(Entry_140493E10* a, Entry_140493E10* b) { return b->nOrder > a->nOrder ? b : a; }\ninline Entry_140493E10* First')
    AX['AND']=['']; AX['BE']=AX['BE'][:1]
    AX['FB']=[base,base.replace(bo,b1),base.replace(bo,b2),base.replace(bo,b3),base.replace(bo,b4)]
    AX['FB']+=['''    Entry_140493E10* pEntry = First(pTarget);
    Entry_140493E10* pBest = nullptr;
    while (pEntry)
    {
'''+bo+'''        pEntry = pEntry->pNext;
    }
    return pBest;''','''    Entry_140493E10* pBest = nullptr;
    if (!pTarget->pList)
        return pBest;
    for (Entry_140493E10* pEntry = pTarget->pList->pHead; pEntry; pEntry = pEntry->pNext)
    {
'''+bo+'''    }
    return pBest;''','''    Entry_140493E10* pBest = nullptr;
    List_140493E10* pList = pTarget->pList;
    if (pList)
    {
    for (Entry_140493E10* pEntry = pList->pHead; pEntry; pEntry = pEntry->pNext)
    {
'''+bo+'''    }
    }
    return pBest;''']
