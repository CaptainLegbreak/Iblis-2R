#include "D2Assert.h"

struct ObjectTxt_14038D2A0
{
    char pad000[0x127];
    unsigned char nFlags127;   // +0x127
};
struct ObjectData_14038D2A0
{
    ObjectTxt_14038D2A0* pObjectTxt;   // +0x00
};
struct D2UnitStrc
{
    int dwUnitType;                         // +0x00
    unsigned int dwClassId;                 // +0x04
    char pad008[8];
    ObjectData_14038D2A0* pObjectData;      // +0x10
    char pad018[0x1BD - 0x18];
    unsigned char nVersion;                 // +0x1BD
};
struct Unit;
struct Event_1400CF410
{
    int nUnitId;                            // 0x00
};
struct D2TxtRecord_0000000140254330
{
    char unk0x00[0x12E];
    unsigned char nOperateFn;               // 0x12E
    char unk0x12F[0x168 - 0x12F];
};
D2TxtRecord_0000000140254330* sub_0000000140254330(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140254330
void* sub_0000000140239E80(D2UnitStrc* pUnit);   // 0x0000000140239E80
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
void SOUNDINST_PlaySound(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180
void OBJECT_SetObjectMode(D2UnitStrc* pUnit, Event_1400CF410* pEvent);   // 0x00000001400CE680
void sub_00000001400CF390(void* pContext);   // 0x00000001400CF390

typedef void (*Handler_1400CF390)(void* pContext, unsigned char* pType);
typedef void (*EventHandler_1400CF390)(D2UnitStrc* pUnit, Unit* pTarget, unsigned char* pType);
struct HandlerEntry_1400CF390
{
    Handler_1400CF390 pfnHandler;           // 0x00
    EventHandler_1400CF390 pfnEvent;        // 0x08
    unsigned char pad10[8];
    int nSoundId;                           // 0x18
};
extern const HandlerEntry_1400CF390 g_0000000141569910[];   // 0x0000000141569910

inline bool HasFlag(D2UnitStrc* pUnit)
{
    return pUnit->dwUnitType == 2 && (pUnit->pObjectData->pObjectTxt->nFlags127 & 1);
}

// 0x00000001400CF410
void sub_00000001400CF410(int nEvent, D2UnitStrc* pUnit, Event_1400CF410* pEvent)
{
    switch (nEvent)
    {
    case 3:
        OBJECT_SetObjectMode(pUnit, pEvent);
        if (HasFlag(pUnit))
            sub_00000001400CF390(pUnit);
        break;
    case 0x15:
    {
        unsigned char* pType = nullptr;
        int nType;
        if (HasFlag(pUnit))
        {
            pType = (unsigned char*)sub_0000000140239E80(pUnit);
            nType = *pType;
        }
        else
            nType = sub_0000000140254330(pUnit->nVersion, pUnit->dwClassId)->nOperateFn;
        Unit* pTarget = CLIENT_FindUnit(pEvent->nUnitId, 0);
        if (!pTarget)
            break;
        if (nType > 0 && nType < 0x17)
        {
            EventHandler_1400CF390 pfnEvent = g_0000000141569910[nType].pfnEvent;
            if (pfnEvent)
                pfnEvent(pUnit, pTarget, pType);
        }
        unsigned char* pCurrent = (unsigned char*)sub_0000000140239E80(pUnit);
        D2_ASSERT(pCurrent);
        D2_ASSERT(*pCurrent < 0x17);
        int nSoundId = g_0000000141569910[*pCurrent].nSoundId;
        if (nSoundId)
            SOUNDINST_PlaySound(nSoundId, pTarget, nullptr, nullptr, false);
        break;
    }
    default:
        D2_ASSERT(false);
    }
}
