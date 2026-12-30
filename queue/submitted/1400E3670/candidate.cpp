#include "D2Assert.h"
#include <string.h>
struct ObjectData_1400E3670
{
    char pad0[8];
    unsigned char nState;                   // 0x08
    unsigned char nFlags;                   // 0x09
};
struct Unit
{
    int type;                               // 0x000
    int classId;                            // 0x004
    char unk0x008[8];
    ObjectData_1400E3670* pObjectData;      // 0x010
    char unk0x018[0x1B6 - 0x018];
    unsigned short n1B6;                      // 0x1B6
    unsigned short n1B8;                      // 0x1B8
    unsigned char n1BA;                     // 0x1BA
};

// the client's units: one hash table of 128 lists for each unit type
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
static __forceinline Unit* CLIENT_FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
Unit* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
extern int g_PlayerIndex;   // 0x0000000141DD2314

#pragma pack(push, 1)
struct Packet_1400E3670
{
    unsigned char nType;                    // 0x00
    unsigned char nFlags;                   // 0x01
    unsigned char nState;                   // 0x02
    int nUnitId;                            // 0x03
    unsigned short nX;                      // 0x07
    unsigned short nY;                      // 0x09
    unsigned char nDir;                     // 0x0B
};
#pragma pack(pop)

inline ObjectData_1400E3670* GetObjectData_1400E3670(Unit* pUnit)
{
    D2_ASSERT(pUnit->type == 2);
    return pUnit->pObjectData;
}

static __forceinline int UNITS_GetClassId(const Unit* pUnit) { if (!pUnit) return -1; return pUnit->classId; }
static __forceinline bool IsPortal(const Unit* p) { switch (UNITS_GetClassId(p)) { case 59: return true; case 60: return true; default: return false; } }
static __forceinline void SetObjectState(Unit* pUnit, unsigned char nState) { GetObjectData_1400E3670(pUnit)->nState = nState; }
static __forceinline unsigned char GetObjectFlags(Unit* pUnit) { return GetObjectData_1400E3670(pUnit)->nFlags; }
static __forceinline void SetObjectFlags(Unit* pUnit, unsigned char nFlags) { GetObjectData_1400E3670(pUnit)->nFlags = nFlags; }
static __forceinline void UpdatePortal(const Packet_1400E3670* pPacket)
{
    Unit* pObject = CLIENT_FindUnit(pPacket->nUnitId, 2);
    if (!pObject)
        return;
    D2_ASSERT(UNITS_GetClassId(pObject) == 59 || UNITS_GetClassId(pObject) == 60);
    SetObjectState(pObject, pPacket->nState);
    unsigned char nFlags = GetObjectFlags(pObject);
    if (pPacket->nFlags & 2)
        nFlags |= 2;
    if (pPacket->nFlags & 1)
        nFlags |= 1;
    SetObjectFlags(pObject, nFlags);
    if (pPacket->nState != 0xFF)
    {
        pObject->n1B6 = pPacket->nX;
        pObject->n1B8 = pPacket->nY;
        pObject->n1BA = pPacket->nDir;
    }
}

// The state of a town portal, and where it leads.
// 0x00000001400E3670
void sub_00000001400E3670(const Packet_1400E3670* pPacket)
{
    Packet_1400E3670 tPacket;
    memcpy(&tPacket, pPacket, sizeof(tPacket));
    D2_ASSERT(sub_000000014006B290(g_PlayerIndex));
    UpdatePortal(&tPacket);
}
