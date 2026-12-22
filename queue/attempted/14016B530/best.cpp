typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct Unit;
struct D2UnitStrc;
struct Unit_14027D6D0;
struct Record_14025BCE0
{
    char pad000[0x13A];
    bool bBlocked;                          // 0x13A
    char pad13B[0x1C0 - 0x13B];
};

struct ItemData_14016B530
{
    char pad00[0x55];
    uint8_t nBodyLoc;                       // 0x55
};

struct UnitView_14016B530
{
    int nType;                              // 0x00
    uint32_t nId;                           // 0x04
    char pad08[0x10 - 0x08];
    ItemData_14016B530* pItemData;          // 0x10
};

struct PlayerView_14016B530
{
    char pad000[0x1BD];
    uint8_t nVersion;                       // 0x1BD
};

struct Settings_077F30
{
    char pad00[0x5C];
    uint8_t nMode;                          // 0x5C
};

struct Request_14016B530
{
    int nUnitId;                            // 0x00
    bool bPending;                          // 0x04
};

struct Result_14016B530
{
    long long nValue;                       // 0x00
};

extern int g_0000000141EBE5EC;   // 0x0000000141EBE5EC
extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688

Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
Record_14025BCE0* sub_000000014025BCE0(uint8_t nVersion, uint32_t nIndex);   // 0x000000014025BCE0
int sub_00000001400C5B40(Unit* p);   // 0x00000001400C5B40
int sub_000000014027F560(D2UnitStrc* pUnit, unsigned char nForm, int bFlag);   // 0x000000014027F560
void* sub_000000014027D6D0(Unit_14027D6D0* pUnit);   // 0x000000014027D6D0
int sub_0000000140286420(void* pContext, Unit* pTarget, int nValue, Result_14016B530* pOutA, Result_14016B530* pOutB, uint8_t nSlot);   // 0x0000000140286420

// 0x000000014016B530
bool sub_000000014016B530(uint8_t nSlot, Unit* pTarget, Request_14016B530* pRequest)
{
    bool bResult = false;
    bool bAllowed;
    if (pRequest->bPending)
    {
        PlayerView_14016B530* pPlayer = (PlayerView_14016B530*)sub_0000000140073B10(g_0000000141EBE5EC);
        uint32_t nIndex = (uint32_t)-1;
        if (pTarget)
            nIndex = ((UnitView_14016B530*)pTarget)->nId;
        int nVersion = !pPlayer ? 0 : pPlayer->nVersion;
        Record_14025BCE0* pRecord = sub_000000014025BCE0(nVersion, nIndex);
        bAllowed = !pRecord || !pRecord->bBlocked;
    }
    else
    {
        bAllowed = true;
    }

    if (pTarget && !sub_00000001400C5B40(pTarget))
    {
        UnitView_14016B530* pView = (UnitView_14016B530*)pTarget;
        uint8_t nBodyLoc = (pView->nType == 4 && pView->pItemData) ? pView->pItemData->nBodyLoc : 0xFF;
        if (nBodyLoc != nSlot && bAllowed)
        {
            Unit* pUnit = pRequest->bPending ? sub_000000014006DD30(pRequest->nUnitId, 0) : sub_0000000140073B10(g_0000000141EBE5EC);
            Settings_077F30* pSettings = g_0000000141E11688;
            int nValue = sub_000000014027F560((D2UnitStrc*)pUnit, nSlot, pSettings ? pSettings->nMode != 1 : 1);
            void* pContext = sub_000000014027D6D0((Unit_14027D6D0*)pUnit);
            Result_14016B530 tResult;
            bResult = sub_0000000140286420(pContext, pTarget, nValue, &tResult, &tResult, nSlot) != 0;
        }
    }
    pRequest->bPending = false;
    return bResult;
}
