#include "D2Assert.h"
struct D2DataTablesStrc
{
    char unk0x00[0x2D0];
    const unsigned int* pStateMask;         // 0x2D0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
struct D2UnitStrc
{
    char pad000[0x1BD];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct Effect_1400C6D30
{
    int nKind;                              // 0x00
    char pad04[4];
    int nFrame;                             // 0x08
    char pad0C[0x2C];
    int nState;                             // 0x38
    int bActive;                            // 0x3C
    char pad40[0x70];
    Effect_1400C6D30* pNext;                // 0xB0
};
struct Effects_1400C6D30
{
    char pad000[0x440];
    Effect_1400C6D30* pFirst;               // 0x440
};
struct Event_1400C6D30
{
    D2UnitStrc* pUnit;                      // 0x00
    Effect_1400C6D30* pFirst;               // 0x08
};
struct Registry_140244490;
Registry_140244490* Events();   // 0x0000000140244490
void Notify(char* pTarget, const void* pEvent);   // 0x000000014006E4A0
unsigned int sub_0000000140255660(D2UnitStrc* pUnit, int nState);   // 0x0000000140255660
void sub_00000001402554A0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x00000001402554A0
int STATES_CheckStateMaskFlagsOnUnit(D2UnitStrc* pUnit, const unsigned int* pStateMask);   // 0x0000000140255A00
// iblis: differs the result and the mask have their own types in the file of 0x0000000140255A00

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline unsigned char GetVersion(const D2UnitStrc* pUnit) { return pUnit ? pUnit->nItemsTxtVersion : 0; }

// The state of an effect ends: the effects of that state stop, and the ones with the next higher state (or the lowest) start.
// 0x00000001400C6D30
void sub_00000001400C6D30(D2UnitStrc* pUnit, Effects_1400C6D30* pEffects, Effect_1400C6D30* pEnded)
{
    const int nState = pEnded->nState;
    const int bHadState = sub_0000000140255660(pUnit, nState);
    if (bHadState)
        sub_00000001402554A0(pUnit, nState, 0);
    if (!STATES_CheckStateMaskFlagsOnUnit(pUnit, DATATBLS_GetDataTables(GetVersion(pUnit))->pStateMask))
    {
        pEnded->nFrame = 0;
        if (bHadState)
            sub_00000001402554A0(pUnit, nState, 1);
    }
    if (bHadState)
        sub_00000001402554A0(pUnit, nState, 1);
    for (Effect_1400C6D30* pEffect = pEffects->pFirst; pEffect; pEffect = pEffect->pNext)
    {
        if (pEffect->nState == nState && pEffect->nKind == 8)
        {
            pEffect->bActive = 0;
            pEffect->nFrame = -1;
        }
    }
    int nNext = 0;
    int nLowest = 0;
    for (Effect_1400C6D30* pEffect = pEffects->pFirst; pEffect; pEffect = pEffect->pNext)
    {
        if (pEffect->nKind == 8)
        {
            if ((nNext == 0 || pEffect->nState < nNext) && pEffect->nState > nState)
                nNext = pEffect->nState;
            if (nLowest == 0 || pEffect->nState < nLowest)
                nLowest = pEffect->nState;
        }
    }
    if (nNext == 0)
        nNext = nLowest;
    for (Effect_1400C6D30* pEffect = pEffects->pFirst; pEffect; pEffect = pEffect->pNext)
    {
        if (pEffect->nState == nNext && pEffect->nKind == 8)
        {
            pEffect->bActive = 1;
            pEffect->nFrame = 0;
        }
    }
    if (pEffects->pFirst)
    {
        char* const pTarget = reinterpret_cast<char*>(Events()) + 0x348;
        Event_1400C6D30 tEvent;
        tEvent.pUnit = pUnit;
        tEvent.pFirst = pEffects->pFirst;
        Notify(pTarget, &tEvent);
    }
}
