struct Unit
{
    char unk0x000[0x1BD];
    unsigned char tableIndex; // 0x1BD
};

struct StatList_1402977F0
{
    char unk0x00[0x20];
    int nState; // 0x20
};
struct StatRecord;
struct Record_1400F94C0;
Record_1400F94C0* sub_00000001400F94C0(unsigned char nVersion, int nId);      // 0x00000001400F94C0
struct StatList;
int BaseStat(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250EA0

static __forceinline int GetStat(unsigned char nVersion, StatList_1402977F0* pStatList, int nStat, unsigned short nLayer)
{
    if (!pStatList)
        return 0;
    Record_1400F94C0* pRecord = sub_00000001400F94C0(nVersion, nStat);
    if (!pRecord)
        return 0;
    return BaseStat((StatList*)pStatList, (nStat << 16) + nLayer, (StatRecord*)pRecord);
}

struct Target_1402977F0
{
    virtual void Destroy(int nFlags);
    virtual void* Invoke(int* pSkill); // 0x08
};

union Callback_1402977F0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;

    __forceinline Target_1402977F0* Get()
    {
        return bHeap ? (Target_1402977F0*)(nValue & ~1ull) : (Target_1402977F0*)this;
    }
    __forceinline void* operator()(int nSkill)
    {
        return Get()->Invoke(&nSkill);
    }
};

struct Visitor_1402977F0
{
    void** pVtbl;                 // 0x00
    Callback_1402977F0 tCallback; // 0x08
};

static __forceinline int GetState(const StatList_1402977F0* pList)
{
    if (!pList)
        return 0;
    return pList->nState;
}

static __forceinline bool Walk(Callback_1402977F0* pCallback, Unit* pOwner, StatList_1402977F0* pList)
{
    unsigned char nVersion;
    if (!pOwner)
        nVersion = 0;
    else
        nVersion = pOwner->tableIndex;
    unsigned short nCount = (unsigned short)GetStat(nVersion, pList, 355, 0);
    for (unsigned short nLayer = 1; nLayer <= nCount; ++nLayer)
    {
        if (GetStat(nVersion, pList, 355, nLayer) > 0)
        {
            unsigned int nSkill = GetStat(nVersion, pList, 354, nLayer);
            if (nSkill > 0 && nSkill < 0xFFFFFFFF)
            {
                if ((*pCallback)(nSkill))
                    return false;
            }
        }
    }
    return true;
}

// Calls the bound callback for every skill the state's list grants (stat 355 counts the layers, stat 354 names the
// skill) until the callback returns something; false stops the caller's walk over the lists.
// The parameters named u<n>_ are never read: they are inferred from the register choice alone.
// 0x00000001402977F0
bool sub_00000001402977F0(Visitor_1402977F0* pThis, Unit*& pUnit, const int& nState, StatList_1402977F0*& pStatList, long long u4_)
{
    StatList_1402977F0* pList = pStatList;
    Callback_1402977F0* pCallback = &pThis->tCallback;
    Unit* pOwner = pUnit;
    return (nState != GetState(pList)) ? true : Walk(pCallback, pOwner, pList);
}
