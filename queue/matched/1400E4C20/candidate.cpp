#include <cstring>

struct Unit;
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the parameters the caller really passes, and types of this unit

struct ObjectData_1400E4C20
{
    char unk0x00[0x34];
    char szOwner[0x40];                     // 0x34
};

struct Unit
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x0C];
    ObjectData_1400E4C20* pObjectData;      // 0x10
    char unk0x18[0x19E];
    unsigned short n1B6;                    // 0x1B6
    unsigned short n1B8;                    // 0x1B8
    unsigned char n1BA;                     // 0x1BA
    unsigned char n1BB;                     // 0x1BB
};

#pragma pack(push, 1)
struct PortalPacket_1400E4C20
{
    unsigned char nHeader;                  // 0x00
    int nPlayerId;                          // 0x01
    char szOwner[0x3D];                     // 0x05
    int nPortalId;                          // 0x42
    unsigned int nTownPortalId;             // 0x46
    unsigned char n4A;                      // 0x4A
    unsigned short n4B;                     // 0x4B
    unsigned short n4D;                     // 0x4D
    unsigned char n4F;                      // 0x4F
};
#pragma pack(pop)

struct RosterId_1400E4C20
{
    int nUnitId;                            // 0x00
    RosterId_1400E4C20* pNext;              // 0x08
};

struct D2RosterUnitStrc
{
    char unk0x00[0x48];
    int nUnitId;                            // 0x48
    char unk0x4C[0x2C];
    RosterId_1400E4C20* pOtherIds;          // 0x78
    int nPending1;                          // 0x80
    int nPending2;                          // 0x84
    char unk0x88[0xC0];
    D2RosterUnitStrc* pNext;                // 0x148
};

struct D2RosterPendingStrc
{
    int nUnitId;                            // 0x00
    int nPending1;                          // 0x04
    int nPending2;                          // 0x08
};

extern D2RosterUnitStrc* g_0000000141DE5628;   // 0x0000000141DE5628
// iblis: differs the parameters the caller really passes, and types of this unit
extern D2RosterPendingStrc gaRosterPending[8];   // 0x0000000141DE5630
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

inline Unit* CLIENT_FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}

inline void CopyString(char* pDst, unsigned long long nSize, const char* pSrc)
{
    const size_t nL = strlen(pSrc);
    const size_t n = nL < nSize - 1 ? nL : nSize - 1;
    memcpy(pDst, pSrc, n);
    pDst[n] = 0;
}

inline void OBJECTS_SetOwnerName(Unit* pUnit, const char* szName)
{
    CopyString(pUnit->pObjectData->szOwner, 0x3D, szName);
}

inline D2RosterUnitStrc* ROSTER_Find(int nUnitId)
{
    D2RosterUnitStrc* pRec = g_0000000141DE5628;
    if (nUnitId == -1)
        return nullptr;
    for (; pRec; pRec = pRec->pNext)
    {
        if (pRec->nUnitId == nUnitId)
            return pRec;
        for (RosterId_1400E4C20* pId = pRec->pOtherIds; pId; pId = pId->pNext)
        {
            if (pId->nUnitId == nUnitId)
                return pRec;
        }
    }
    return nullptr;
}

inline void ROSTER_LinkTownPortal(int nUnitId, int nPortalId, int nTownPortalId)
{
    D2RosterUnitStrc* pRec = ROSTER_Find(nUnitId);
    if (pRec)
    {
        pRec->nPending1 = nPortalId;
        pRec->nPending2 = nTownPortalId;
        return;
    }
    for (int i = 0; i < 8; ++i)
    {
        if (gaRosterPending[i].nUnitId == 0)
        {
            gaRosterPending[i].nUnitId = nUnitId;
            gaRosterPending[i].nPending1 = nPortalId;
            gaRosterPending[i].nPending2 = nTownPortalId;
            return;
        }
    }
    sub_0000000140B57020("Roster", 4, "<>", 0, "RosterLinkTownPortal - Unable to defer town portal id linkage.");
}

// Names the two ends of a town portal after the player who opened it, and ties them to that player's roster entry.
// 0x00000001400E4C20
void sub_00000001400E4C20(const PortalPacket_1400E4C20* pPacket)
{
    int nPlayerId = pPacket->nPlayerId;
    int nPortalId = pPacket->nPortalId;
    unsigned int nTownPortalId = pPacket->nTownPortalId;
    Unit* pPortal = CLIENT_FindUnit(nPortalId, 2);
    if (pPortal)
    {
        OBJECTS_SetOwnerName(pPortal, pPacket->szOwner);
        pPortal->n1B6 = pPacket->n4B;
        pPortal->n1B8 = pPacket->n4D;
        pPortal->n1BA = pPacket->n4A;
        pPortal->n1BB = pPacket->n4F;
    }
    if (nTownPortalId != -1)
    {
        Unit* pTownPortal = CLIENT_FindUnit(nTownPortalId, 2);
        if (pTownPortal)
        {
            OBJECTS_SetOwnerName(pTownPortal, pPacket->szOwner);
            pTownPortal->n1BB = pPacket->n4F;
        }
        ROSTER_LinkTownPortal(nPlayerId, nPortalId, nTownPortalId);
    }
}
