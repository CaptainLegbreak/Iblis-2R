// State and layered stat interfaces follow D2MOO (MIT); Warlock and small-vector fields are build-specific.
struct D2UnitStrc;
struct D2StatListStrc;
struct UnitVector;
struct GameAllocator;

using Size = unsigned long long;
using StateRemovalCallback = void (*)(unsigned char, D2UnitStrc*, int, D2StatListStrc*);

struct D2GameStrc
{
    char pad0[0x106];
    unsigned char nDataSet;
};

struct D2SkillsTxt
{
    char pad0[0x80];
    int nAuraLengthCalc;
    char pad84[0x1c];
    short nAuraSourceState;
    short nAuraTargetState;
    char pada4[0xf0];
    int nTargetLimitCalc;
};

struct StateListParams
{
    D2UnitStrc* pCaster;
    D2UnitStrc* pTarget;
    int nSkillId;
    int nSkillLevel;
    int nDuration;
    int nExpireFrame;
    int nFlags;
    int nState;
    StateRemovalCallback pCallback;
};

struct ReserveCheck
{
    const int* pSkillId;
    const Size* pInlineCapacity;
    const int* pLimit;
};

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

struct GameAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(GameAllocator*, void*);
};

struct GameAllocator
{
    const GameAllocatorVTable* pVTable;
};

bool D2_ReportSizeComparison(D2DetailedAssertSite*, const Size*, const Size*); // 0x0000000140075BF0
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char, int); // 0x0000000140097790
int sub_00000001402141A0(unsigned char); // 0x00000001402141A0
int STATLIST_GetStatValue(unsigned char, D2StatListStrc*, int, unsigned short); // 0x00000001402F5DF0
void STATLIST_SetStatIfListIsValid(unsigned char, D2StatListStrc*, int, int, unsigned short); // 0x00000001402F7C00
int STATES_CheckState(D2UnitStrc*, int); // 0x00000001403351B0
int UNITS_GetUnitId(D2UnitStrc*, const char*, int); // 0x000000014034A330
int GetUnitCastId(D2UnitStrc*); // 0x000000014034B6C0
int UNITS_GetUnitType(D2UnitStrc*); // 0x000000014034B9D0
int sub_00000001403B5160(unsigned char, D2UnitStrc*, int, int, int); // 0x00000001403B5160
D2StatListStrc* sub_0000000140433D20(StateListParams*); // 0x0000000140433D20
int sub_0000000140435920(unsigned char, D2StatListStrc*, int); // 0x0000000140435920
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc*, D2UnitStrc*); // 0x000000014048FE20
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc*, int, int); // 0x000000014048FE80
bool sub_000000014051DCE0(ReserveCheck*); // 0x000000014051DCE0
void sub_000000014051E380(UnitVector*, Size); // 0x000000014051E380
void sub_0000000140524260(unsigned char, D2UnitStrc*, int, D2StatListStrc*); // 0x0000000140524260
GameAllocator* FOG_GetAllocator(); // 0x00000001412063C0

struct alignas(16) UnitVector
{
    D2UnitStrc** pData;
    Size nSize;
    Size nCapacity;
    alignas(D2UnitStrc*) unsigned char aInlineStorage[20 * sizeof(D2UnitStrc*)];

    static constexpr Size InlineFlag = 1ull << 63;

    __forceinline UnitVector()
    {
        pData = reinterpret_cast<D2UnitStrc**>(aInlineStorage);
        nCapacity = InlineFlag | 20;
        nSize = 0;
    }

    __forceinline ~UnitVector()
    {
        if (!(nCapacity & InlineFlag))
        {
            D2UnitStrc** const pAllocation = pData;
            GameAllocator* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }

    __forceinline D2UnitStrc** begin() { return pData; }
    __forceinline D2UnitStrc** end() { return pData + nSize; }

    __forceinline void push(D2UnitStrc* const& value)
    {
        const Size nLimit = nCapacity & ~InlineFlag;
        const Size nIndex = static_cast<Size>((reinterpret_cast<long long>(&value) - reinterpret_cast<long long>(pData)) >> 3);
        if (nSize == nLimit)
            sub_000000014051E380(this, nLimit + 1);
        D2UnitStrc** const pEnd = pData + nSize;
        if (nIndex < nSize)
            *pEnd = pData[nIndex];
        else
            *pEnd = value;
        ++nSize;
    }

    __forceinline D2UnitStrc*& get(Size n)
    {
        if (n >= nSize)
        {
            if ([&n, this](...) -> bool
            {
#line 459 "package_cache\\blz\\3.11.4\\include\\blz\\vector.h"
                static D2DetailedAssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed", "BC_ASSERT: n < m_size" };
                return D2_ReportSizeComparison(&site, &n, &nSize);
            }())
                __debugbreak();
        }
        return pData[n];
    }
};

// 0x0000000140524820
int sub_0000000140524820(D2GameStrc* pGame, D2UnitStrc* pCaster, int nIncomingSkillId, int nSkillLevel)
{
    const int nSkillId = nIncomingSkillId;
    if (!SKILLS_GetTargetUnit(pGame, pCaster))
        return 0;
    const D2SkillsTxt* const pSkill = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkill || pSkill->nAuraSourceState < 0 || pSkill->nAuraSourceState >= sub_00000001402141A0(pGame->nDataSet))
        return 0;
    if (pSkill->nAuraTargetState < 0 || pSkill->nAuraTargetState >= sub_00000001402141A0(pGame->nDataSet))
        return 0;

    alignas(8) const int nMaxTargets = sub_00000001403B5160(pGame->nDataSet, pCaster, pSkill->nTargetLimitCalc, nSkillId, nSkillLevel);
    if (nMaxTargets <= 0)
        return 1;

    StateListParams tParams;
    tParams.pCaster = pCaster;
    tParams.pTarget = pCaster;
    tParams.nSkillId = nSkillId;
    tParams.nSkillLevel = nSkillLevel;
    tParams.nDuration = sub_00000001403B5160(pGame->nDataSet, pCaster, pSkill->nAuraLengthCalc, nSkillId, nSkillLevel);
    tParams.nExpireFrame = -1;
    tParams.nFlags = 0;
    tParams.nState = pSkill->nAuraSourceState;
    tParams.pCallback = sub_0000000140524260;
    D2StatListStrc* const pList = sub_0000000140433D20(&tParams);
    if (!pList)
        return 0;

    const int nCastId = GetUnitCastId(pCaster);
    const int nAppliedCastId = sub_0000000140435920(pGame->nDataSet, pList, nCastId);
    STATLIST_SetStatIfListIsValid(pGame->nDataSet, pList, 0x15e, nSkillId, 0);
    STATLIST_SetStatIfListIsValid(pGame->nDataSet, pList, 0x15f, nSkillLevel, 0);
    STATLIST_SetStatIfListIsValid(pGame->nDataSet, pList, 0xca, nAppliedCastId, 0);

    unsigned short nCount = static_cast<unsigned short>(STATLIST_GetStatValue(pGame->nDataSet, pList, 0x54, 0));
    if (nCount)
    {
        const Size nInlineCapacity = 20;
        UnitVector targets;
        sub_000000014051E380(&targets, static_cast<Size>(nMaxTargets));
        if (static_cast<Size>(nMaxTargets) > nInlineCapacity)
        {
            ReserveCheck check{&nSkillId, &nInlineCapacity, &nMaxTargets};
            if (sub_000000014051DCE0(&check))
                __debugbreak();
        }

        unsigned short i = 0;
        do
        {
            const int nUnitType = STATLIST_GetStatValue(pGame->nDataSet, pList, 0x161, i);
            const int nUnitId = STATLIST_GetStatValue(pGame->nDataSet, pList, 0x162, i);
            D2UnitStrc* const pUnit = SUNIT_GetServerUnit(pGame, nUnitType, nUnitId);
            targets.push(pUnit);
        } while (++i < nCount);

        bool bChanged = false;
        for (D2UnitStrc*& pUnit : targets)
        {
            if (!pUnit || !STATES_CheckState(pUnit, pSkill->nAuraTargetState))
            {
                pUnit = nullptr;
                bChanged = true;
            }
        }

        if (bChanged)
        {
            unsigned short nValid = 0;
            for (unsigned short i = 0; i < targets.nSize; ++i)
            {
                STATLIST_SetStatIfListIsValid(pGame->nDataSet, pList, 0x161, 0, i);
                STATLIST_SetStatIfListIsValid(pGame->nDataSet, pList, 0x162, 0, i);
                if (D2UnitStrc* const pUnit = targets.get(i))
                {
                    const int nUnitType = UNITS_GetUnitType(pUnit);
                    STATLIST_SetStatIfListIsValid(pGame->nDataSet, pList, 0x161, nUnitType, nValid);
#line 1860 "D2Game\\src\\Skills\\SkillWar.cpp"
                    const int nUnitId = UNITS_GetUnitId(pUnit, __FILE__, __LINE__);
                    STATLIST_SetStatIfListIsValid(pGame->nDataSet, pList, 0x162, nUnitId, nValid);
                    ++nValid;
                }
            }
            STATLIST_SetStatIfListIsValid(pGame->nDataSet, pList, 0x54, nValid, 0);
            nCount = nValid;
        }
    }

    STATLIST_SetStatIfListIsValid(pGame->nDataSet, pList, 0x54, nCount, 0);
    if (nCount >= nMaxTargets)
        return 0;
    return 1;
}
