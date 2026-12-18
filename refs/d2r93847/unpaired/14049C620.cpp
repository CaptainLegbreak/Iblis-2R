#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc;
struct D2MonUModTxt
{
    unsigned char pad0000[7];
    unsigned char bTransferToMinion;
};

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};
bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite); // 0x0000000140075FF0
#define D2_BC_ASSERT(expr, details) \
    do { if (!(expr)) { if ([](...) -> bool { \
        static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", details }; \
        return D2_ReportDetailedAssert(&site); }()) __debugbreak(); } } while (0)

unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit); // 0x000000014034A0E0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x000000014034A330
unsigned char* MONSTERS_GetUniqueModifiers(D2UnitStrc* pUnit); // 0x000000014038E310
void MONSTERS_SetTypeFlag(D2UnitStrc* pUnit, unsigned short nFlag, bool bSet); // 0x000000014038E710
D2UnitStrc* sub_0000000140492B00(D2GameStrc* pGame, D2UnitStrc* pLeader, int nClassId, int nMode, int nSpawnType, unsigned short nFlags); // 0x0000000140492B00
const D2MonUModTxt* sub_00000001404983C0(unsigned char nDataSet, int nUniqueModifier); // 0x00000001404983C0
void MONSTERUNIQUE_SetHostileAiFlag08(D2UnitStrc* pUnit); // 0x000000014049E090
void sub_00000001404A4FC0(D2GameStrc* pGame, D2UnitStrc* pMaster, D2UnitStrc* pMinion); // 0x00000001404A4FC0
void sub_00000001404A5800(D2GameStrc* pGame, D2UnitStrc* pUnit, int nOwnerId, int nOwnerType, int bFlag1, int bFlag2); // 0x00000001404A5800
void sub_00000001405971B0(D2UnitStrc* pMinion, D2UnitStrc* pMaster); // 0x00000001405971B0

// 0x000000014049C620
bool MONSTERUNIQUE_SpawnMinion(D2GameStrc* pGame, D2UnitStrc* pLeader, short nClassId)
{
    D2UnitStrc* pMinion = sub_0000000140492B00(pGame, pLeader, nClassId, 1, 3, 0xA48);
    if (pMinion)
    {
        const unsigned char* ptSrc = MONSTERS_GetUniqueModifiers(pLeader);
        unsigned char* ptDst = MONSTERS_GetUniqueModifiers(pMinion);
#line 728 "D2Game\\src\\Monster\\MonsterUnique.cpp"
        D2_BC_ASSERT(ptSrc && ptDst, "BC_ASSERT: ptSrc && ptDst");
        if (ptSrc && ptDst)
        {
            int nCount = 0;
            for (unsigned char* pEntry = ptDst; nCount < 9; ++pEntry, ++nCount)
            {
                if (!*pEntry)
                    break;
            }
            if (nCount < 9)
            {
                unsigned char* pEntry = ptDst + static_cast<unsigned int>(nCount);
                do
                {
                    const unsigned char nMod = *ptSrc;
                    if (!nMod)
                        break;
                    const D2MonUModTxt* pRecord = sub_00000001404983C0(UNITS_GetDataSet(pLeader), nMod);
                    if (!pRecord)
                        break;
                    if (pRecord->bTransferToMinion)
                    {
                        *pEntry = *ptSrc;
                        ++pEntry;
                    }
                    ++ptSrc;
                } while (++nCount < 9);
            }
        }

#line 4740 "D2Game\\src\\Monster\\MonsterUnique.cpp"
        sub_00000001404A5800(pGame, pMinion, UNITS_GetUnitId(pLeader, __FILE__, __LINE__), 1, 0, 0);
        sub_00000001404A4FC0(pGame, pLeader, pMinion);
        sub_00000001405971B0(pMinion, pLeader);
        MONSTERS_SetTypeFlag(pMinion, 0x10, true);
        MONSTERS_SetTypeFlag(pMinion, 0x400, true);
        MONSTERUNIQUE_SetHostileAiFlag08(pMinion);
    }
    return pMinion != nullptr;
}

