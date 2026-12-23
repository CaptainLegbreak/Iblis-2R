#include "D2Assert.h"

struct ObjectTxt_1403E5840
{
    char pad000[0x127];
    unsigned char nFlags127;   // +0x127
};
struct ObjectData_1403E5840
{
    ObjectTxt_1403E5840* pObjectTxt;   // +0x00
};
struct D2UnitStrc
{
    int dwUnitType;                         // +0x00
    unsigned int dwClassId;                 // +0x04
    char pad008[8];
    ObjectData_1403E5840* pObjectData;      // +0x10
    char pad018[0x1BD - 0x18];
    unsigned char nVersion;                 // +0x1BD
};
struct Unit;
struct Event_1400E6AC0
{
    int nUnitId;                            // 0x00
};
struct D2TxtRecord_000000014029C050
{
    char unk0x00[0x12E];
    unsigned char nOperateFn;               // 0x12E
    char unk0x12F[0x168 - 0x12F];
};
D2TxtRecord_000000014029C050* sub_000000014029C050(unsigned char nVersion, unsigned int nIndex);   // 0x000000014029C050
void* sub_0000000140280E20(D2UnitStrc* pUnit);   // 0x0000000140280E20
Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
void sub_000000014010F530(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x000000014010F530
void sub_00000001400E5D30(D2UnitStrc* pUnit, Event_1400E6AC0* pEvent);   // 0x00000001400E5D30
void sub_00000001400E6A40(void* pContext);   // 0x00000001400E6A40

typedef void (*Handler_1400E6A40)(void* pContext, unsigned char* pType);
typedef void (*EventHandler_1400E6A40)(D2UnitStrc* pUnit, Unit* pTarget, unsigned char* pType);
struct HandlerEntry_1400E6A40
{
    Handler_1400E6A40 pfnHandler;           // 0x00
    EventHandler_1400E6A40 pfnEvent;        // 0x08
    unsigned char pad10[8];
    int nSoundId;                           // 0x18
};
extern const HandlerEntry_1400E6A40 g_0000000141607820[];   // 0x0000000141607820

inline bool HasFlag(D2UnitStrc* pUnit)
{
    return pUnit->dwUnitType == 2 && (pUnit->pObjectData->pObjectTxt->nFlags127 & 1);
}

// 0x00000001400E6AC0
void sub_00000001400E6AC0(int nEvent, D2UnitStrc* pUnit, Event_1400E6AC0* pEvent)
{
    switch (nEvent)
    {
    case 3:
        sub_00000001400E5D30(pUnit, pEvent);
        if (HasFlag(pUnit))
            sub_00000001400E6A40(pUnit);
        break;
    case 0x15:
    {
        unsigned char* pType = nullptr;
        int nType;
        if (HasFlag(pUnit))
        {
            pType = (unsigned char*)sub_0000000140280E20(pUnit);
            nType = *pType;
        }
        else
            nType = sub_000000014029C050(pUnit->nVersion, pUnit->dwClassId)->nOperateFn;
        Unit* pTarget = sub_000000014006DD30(pEvent->nUnitId, 0);
        if (!pTarget)
            break;
        if (nType > 0 && nType < 0x17)
        {
            EventHandler_1400E6A40 pfnEvent = g_0000000141607820[nType].pfnEvent;
            if (pfnEvent)
                pfnEvent(pUnit, pTarget, pType);
        }
        unsigned char* pCurrent = (unsigned char*)sub_0000000140280E20(pUnit);
        D2_ASSERT(pCurrent);
        D2_ASSERT(*pCurrent < 0x17);
        int nSoundId = g_0000000141607820[*pCurrent].nSoundId;
        if (nSoundId)
            sub_000000014010F530(nSoundId, pTarget, nullptr, nullptr, false);
        break;
    }
    default:
        D2_ASSERT(false);
    }
}
