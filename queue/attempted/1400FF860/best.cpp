#include "D2Assert.h"
struct ObjectData_1400FF860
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
    ObjectData_1400FF860* pObjectData;      // 0x010
    char unk0x018[0x1B6 - 0x018];
    unsigned short nX;                      // 0x1B6
    unsigned short nY;                      // 0x1B8
    unsigned char nDir;                     // 0x1BA
};

Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

#pragma pack(push, 1)
struct Packet_1400FF860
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

inline ObjectData_1400FF860* GetObjectData_1400FF860(Unit* pUnit)
{
    D2_ASSERT(pUnit->type == 2);
    return pUnit->pObjectData;
}

// 0x00000001400FF860
void sub_00000001400FF860(Packet_1400FF860* pPacket)
{
    Packet_1400FF860 tPacket = *pPacket;
    Unit* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    D2_ASSERT(pPlayer);
    Unit* pObject = sub_000000014006DD30(tPacket.nUnitId, 2);
    if (!pObject)
        return;
    int nClass = pObject->classId;
    if (nClass != 59 && nClass != 60) { D2_ASSERT(false); }
    GetObjectData_1400FF860(pObject)->nState = tPacket.nState;
    ObjectData_1400FF860* pData = GetObjectData_1400FF860(pObject);
    unsigned char nFlags = pData->nFlags;
    if (tPacket.nFlags & 2)
        nFlags |= 2;
    if (tPacket.nFlags & 1)
        nFlags |= 1;
    pData->nFlags = nFlags;
    if (tPacket.nState != 0xFF)
    {
        pObject->nX = tPacket.nX;
        pObject->nY = tPacket.nY;
        pObject->nDir = tPacket.nDir;
    }
}
