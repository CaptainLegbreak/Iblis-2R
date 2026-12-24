#include <cstring>
#include "D2Assert.h"

struct D2GameStrc;
struct D2PacketStrc
{
    D2PacketStrc* pNext;                    // 0x00
    unsigned char nHeader;                  // 0x08
    char unk0x09[0x7];
    unsigned short wSkillId;                // 0x10
    unsigned char nSkillLevel;              // 0x12
    unsigned char nTargetType;              // 0x13
    int nTargetId;                          // 0x14
    unsigned char nFlag;                    // 0x18
    char unk0x19[0x17];
};
struct StatListEx
{
    char unk0x000[0x1C];
    int dwFlags;                            // 0x01C
    char unk0x020[0xAD0];
    unsigned int aStateFlags[8];            // 0xAF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0x4];
    int dwUnitId;                           // 0x008
    char unk0x0C[0x7C];
    StatListEx* stats;                // 0x088
    char unk0x90[0x48];
    D2GameStrc* pUnkD8;                      // 0x0D8
    char unk0xE0[0x88];
    D2PacketStrc* pFirstPacket;             // 0x168
    D2PacketStrc* pLastPacket;              // 0x170
    char unk0x178[0x45];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct sub_0000000140B4D810_Object;
extern sub_0000000140B4D810_Object g_0000000141D26430;   // 0x0000000141D26430
struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern _RTL_SRWLOCK g_0000000141D264C8;   // 0x0000000141D264C8
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
void* sub_0000000140B4DC60(sub_0000000140B4D810_Object* pPool);   // 0x0000000140B4DC60
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540
int SKILLITEM_HandleItemEffectSkill(D2GameStrc* pUnkD8, D2UnitStrc* pUnit, int nParam3, int nParam4, void* pParam5, int nX, int nY, int* p8, int* p9, int* pOutX, int* pOutY, int n12);   // 0x000000014041F2E0

struct D2DataTablesStrc
{
    char unk0x000[0x298];
    int nStateCount;                        // 0x298
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

const int g_dwBitMasks[32]={0x1u,0x2u,0x4u,0x8u,0x10u,0x20u,0x40u,0x80u,0x100u,0x200u,0x400u,0x800u,0x1000u,0x2000u,0x4000u,0x8000u,0x10000u,0x20000u,0x40000u,0x80000u,0x100000u,0x200000u,0x400000u,0x800000u,0x1000000u,0x2000000u,0x4000000u,0x8000000u,0x10000000u,0x20000000u,0x40000000u,0x80000000u}; // 0x0000000141578EC0
const int g_dwInvBitMasks[32]={0xfffffffeu,0xfffffffdu,0xfffffffbu,0xfffffff7u,0xffffffefu,0xffffffdfu,0xffffffbfu,0xffffff7fu,0xfffffeffu,0xfffffdffu,0xfffffbffu,0xfffff7ffu,0xffffefffu,0xffffdfffu,0xffffbfffu,0xffff7fffu,0xfffeffffu,0xfffdffffu,0xfffbffffu,0xfff7ffffu,0xffefffffu,0xffdfffffu,0xffbfffffu,0xff7fffffu,0xfeffffffu,0xfdffffffu,0xfbffffffu,0xf7ffffffu,0xefffffffu,0xdfffffffu,0xbfffffffu,0x7fffffffu}; // 0x0000000141578E10

inline bool STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
        return false;
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return false;
    }
    if (nState >= DATATBLS_GetDataTables(pUnit->nItemsTxtVersion)->nStateCount)
        return false;
    StatListEx* stats = pUnit->stats;
    if (!stats || stats->dwFlags >= 0)
        return false;
    return (stats->aStateFlags[nState >> 5] & g_dwBitMasks[nState & 31]) != 0;
}

inline void UNITS_AddPacket(D2UnitStrc* pUnit, D2PacketStrc* pPacket)
{
    if (!pUnit->pFirstPacket)
        pUnit->pFirstPacket = pPacket;
    if (pUnit->pLastPacket)
        pUnit->pLastPacket->pNext = pPacket;
    pUnit->pLastPacket = pPacket;
    sub_0000000140262540(pUnit);
}

inline D2PacketStrc* PACKET_Alloc()
{
    AcquireSRWLockExclusive(&g_0000000141D264C8);
    D2PacketStrc* pPacket = static_cast<D2PacketStrc*>(sub_0000000140B4DC60(&g_0000000141D26430));
    ReleaseSRWLockExclusive(&g_0000000141D264C8);
    memset(pPacket, 0, sizeof(*pPacket));
    return pPacket;
}

inline void PACKET_SendUnitSkillOnTarget(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nTargetType, int nTargetId, int nFlag)
{
    D2PacketStrc* pPacket = PACKET_Alloc();
    pPacket->nHeader = 0x99;
    pPacket->wSkillId = nSkillId;
    pPacket->nSkillLevel = nSkillLevel;
    pPacket->nTargetType = nTargetType;
    pPacket->nTargetId = nTargetId;
    pPacket->nFlag = nFlag;
    UNITS_AddPacket(pUnit, pPacket);
}

// Starts a unit's skill on a target unit and queues the packet that shows it, unless the unit has state 54. 0 when it can't.
// 0x000000014041F760
int sub_000000014041F760(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, D2UnitStrc* pTarget, int nFlag)
{
    if (!pUnit || !pTarget)
        return 0;
    if (!pUnit->pUnkD8)
        return 0;
    if (STATES_CheckState(pUnit, 54))
        return 0;
    int nTargetType = 6;
    int nTargetId = -1;
    int nX = 0;
    int nY = 0;
    if (!SKILLITEM_HandleItemEffectSkill(pUnit->pUnkD8, pUnit, nSkillId, nSkillLevel, pTarget, 0, 0, &nTargetType, &nTargetId, &nX, &nY, nFlag))
        return 0;
    int nPacketType = nTargetType;
    int nPacketId;
    if (nPacketType == 6)
    {
        nPacketType = pTarget->dwUnitType;
        nPacketId = pTarget->dwUnitId;
    }
    else
    {
        nPacketId = nTargetId;
    }
    PACKET_SendUnitSkillOnTarget(pUnit, nSkillId, nSkillLevel, nPacketType, nPacketId, nFlag);
    return 1;
}
