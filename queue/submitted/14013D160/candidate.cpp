typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct Unit;
struct D2UnitStrc;
struct Unit_140236970;
struct Record_140214DE0
{
    char pad000[0x13A];
    bool nFlag13A;                          // 0x13A
    char pad13B[0x1C0 - 0x13B];
};

struct ItemData_14013D160
{
    char pad00[0x55];
    uint8_t nBodyLoc;                       // 0x55
};

struct UnitView_14013D160
{
    int nType;                              // 0x00
    uint32_t nId;                           // 0x04
    char pad08[0x10 - 0x08];
    ItemData_14013D160* pItemData;          // 0x10
};

struct PlayerView_14013D160
{
    char pad000[0x1BD];
    uint8_t nVersion;                       // 0x1BD
};

struct Settings_077F30
{
    char pad00[0x5C];
    uint8_t n5C;                          // 0x5C
};

struct Request_14013D160
{
    int nUnitId;                            // 0x00
    bool bPending;                          // 0x04
};

struct Result_14013D160
{
    long long nValue;                       // 0x00
};

extern int g_PlayerIndex;   // 0x0000000141DD2314
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448

Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
// the client's units: one hash table of 128 lists for each unit type
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline Unit* CLIENT_FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
Record_140214DE0* sub_0000000140214DE0(uint8_t nVersion, uint32_t nIndex);   // 0x0000000140214DE0
int sub_00000001400AE610(Unit* p);   // 0x00000001400AE610
int sub_00000001402385C0(D2UnitStrc* pUnit, unsigned char nForm, int bFlag);   // 0x00000001402385C0
void* sub_0000000140236970(Unit_140236970* pUnit);   // 0x0000000140236970
int sub_000000014023F460(void* pContext, Unit* pTarget, int nValue, Result_14013D160* pOutA, Result_14013D160* pOutB, uint8_t nSlot);   // 0x000000014023F460

// non-original: stands for inlined code of the original that has a small byte buffer the compiler drops again. With such a
// buffer the function is laid out as if it needed a stack cookie, which keeps the parameters' home slots and registers free.
__forceinline void DroppedBuffer_14013D160(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}

// 0x000000014013D160
bool sub_000000014013D160(uint8_t nSlot, Unit* pTarget, Request_14013D160* pRequest)
{
    DroppedBuffer_14013D160(3);
    bool bResult = false;
    bool bAllowed;
    if (pRequest->bPending)
    {
        PlayerView_14013D160* pPlayer = (PlayerView_14013D160*)sub_000000014006B290(g_PlayerIndex);
        uint32_t nIndex = (uint32_t)-1;
        if (pTarget)
            nIndex = ((UnitView_14013D160*)pTarget)->nId;
        Record_140214DE0* pRecord = sub_0000000140214DE0(!pPlayer ? (unsigned char)0 : pPlayer->nVersion, nIndex);
        bAllowed = !pRecord || !pRecord->nFlag13A;
    }
    else
    {
        bAllowed = true;
    }

    if (pTarget && !sub_00000001400AE610(pTarget))
    {
        struct W_pView_5 { UnitView_14013D160* v; }; W_pView_5 w_pView; w_pView.v = (UnitView_14013D160*)pTarget; UnitView_14013D160*& pView = w_pView.v;
        uint8_t nBodyLoc = (pView->nType == 4 && pView->pItemData) ? pView->pItemData->nBodyLoc : 0xFF;
        if (nBodyLoc != nSlot && bAllowed)
        {
            Unit* pUnit = pRequest->bPending ? CLIENT_FindUnit(pRequest->nUnitId, 0) : sub_000000014006B290(g_PlayerIndex);
            Settings_077F30* pSettings = g_0000000141D22448;
            int nValue = sub_00000001402385C0((D2UnitStrc*)pUnit, nSlot, pSettings ? pSettings->n5C != 1 : 1);

            Result_14013D160 tResult;
            bResult = sub_000000014023F460((sub_0000000140236970((Unit_140236970*)pUnit)), pTarget, nValue, &tResult, &tResult, nSlot) != 0;
        }
    }
    pRequest->bPending = false;
    return bResult;
}
