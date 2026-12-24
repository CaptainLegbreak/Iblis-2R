// Spawns the herald of a desecrated region: checks the level id and the region's entry, picks the next herald slot,
// spawns the herald when the room is in that level, records the result in the region's list, and tells the clients
// (after the inlined anti-tamper check of the send function's address).
#include "D2Assert.h"
#include <intrin.h>

extern "C" unsigned char __cdecl _rotl8(unsigned char nValue, unsigned char nShift);
extern "C" unsigned char __cdecl _rotr8(unsigned char nValue, unsigned char nShift);
#pragma intrinsic(_rotl8, _rotr8)

// The bodies verified for 0x0000000140078480 and 0x0000000140078490, here because the caller was compiled
// knowing which registers they leave alone (LTCG).
// 0x0000000140078480
static __declspec(noinline) void sub_0000000140078480(unsigned char* pByte)
{
    unsigned char n = _rotr8(*pByte, 3);
    n ^= 0xD0;
    n -= 0x45;
    *pByte = _rotr8(n, 2);
}

// 0x0000000140078490
static __declspec(noinline) void sub_0000000140078490(unsigned char* pByte)
{
    unsigned char n = _rotl8(*pByte, 2);
    n += 0x45;
    n ^= 0xD0;
    *pByte = _rotl8(n, 3);
}

struct Guard_140138250
{
    unsigned char pad00[0x11];
    unsigned char nExpected;                // 0x11
};
struct ModuleRange_1403DF170
{
    const char* pBase;                      // 0x00
    unsigned long long nSize;               // 0x08
};
static const unsigned char g_0000000141717CC8[16] = { 0x0C, 0x05, 0x09, 0x02, 0x08, 0x01, 0x06, 0x03, 0x0F, 0x0E, 0x04, 0x07, 0x0B, 0x0D, 0x0A, 0x00 };
static const unsigned char g_0000000141717CE8[16] = { 0x0F, 0x05, 0x03, 0x07, 0x0A, 0x01, 0x06, 0x0B, 0x04, 0x02, 0x0E, 0x0C, 0x00, 0x0D, 0x09, 0x08 };
extern Guard_140138250* g_0000000141D68208;   // 0x0000000141D68208
extern ModuleRange_1403DF170* g_0000000141D68230;   // 0x0000000141D68230

struct D2LevelStrc
{
    char unk0x000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2RoomExStrc
{
    char unk0x00[0x90];
    D2LevelStrc* pLevel;                    // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2RoomExStrc* data;                     // 0x18
};
struct D2ClientStrc
{
    char unk0x000[0x658];
    D2ClientStrc* pNext;                    // 0x658
};
struct Element_1403DFCA0
{
    int nKind;                              // 0x00
    unsigned short nArg;                    // 0x04
    int nUnitId;                            // 0x08
    int nSlot;                              // 0x0C
};
struct GrowArray_1403DFCA0
{
    Element_1403DFCA0* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10
};
struct List_1403DDB40;
struct Region_1403DF170
{
    char unk0x000[0x2F1];
    bool bActive;                           // 0x2F1
    char unk0x2F2[0x2F8 - 0x2F2];
    GrowArray_1403DFCA0 tHeralds;           // 0x2F8
    char unk0x310[0x320 - 0x310];
    char tSlots[1];                         // 0x320
};
struct D2GameStrc
{
    char unk0x000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x138 - 0x107];
    D2ClientStrc* pClientList;              // 0x138
    char unk0x140[0x1D0 - 0x140];
    Region_1403DF170* pRegions[1];          // 0x1D0
};
struct D2DataTablesStrc
{
    char unk0x0000[0x1488];
    int nLevelsRecords;                     // 0x1488
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
#pragma pack(push, 1)
struct Packet_1403DF170
{
    unsigned char nHeader;                  // 0x00
    unsigned char nType;                    // 0x01
    unsigned char nPad;                     // 0x02
    int nLevelId;                           // 0x03
    unsigned char aRest[0x22 - 7];          // 0x07
};
#pragma pack(pop)
struct D2UnitStrc;
struct Param2_1403DDB40 { int value; };

void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
int sub_00000001403DDAC0(D2GameStrc* pGame);   // 0x00000001403DDAC0
void* sub_00000001403DDB40(D2GameStrc* pGame, void* pList, Param2_1403DDB40 nIndex);   // 0x00000001403DDB40
int sub_00000001403DEE80(D2GameStrc* pGame, int nLevelId, D2UnitStrc* pOwner, int nX, int nY, int nSlot, bool* pValid);   // 0x00000001403DEE80
Element_1403DFCA0* sub_00000001403DFCA0(GrowArray_1403DFCA0* pArray, const Element_1403DFCA0* pValue);   // 0x00000001403DFCA0
bool sub_000000014033F8B0(D2ClientStrc* pClient);   // 0x000000014033F8B0
void sub_000000014033F8A0(D2ClientStrc* pClient, Packet_1403DF170* pPacket);   // 0x000000014033F8A0

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}
__forceinline unsigned char Encode_1403DF170(unsigned char n)
{
    const unsigned char e = (unsigned char)(_rotl8((unsigned char)(_rotr8(n, 3) ^ 0xC7), 3) ^ 0xCE);
    return (unsigned char)((g_0000000141717CC8[e >> 4] << 4) | g_0000000141717CC8[e & 0xF]);
}
__forceinline unsigned char Decode_140138250(unsigned char n)
{
    unsigned char d = (unsigned char)((g_0000000141717CE8[n >> 4] << 4) | g_0000000141717CE8[n & 0xF]);
    d ^= 0xCE;
    return _rotl8((unsigned char)(_rotr8(d, 3) ^ 0xC7), 3);
}
__forceinline void CheckSendFunction_1403DF170()
{
    unsigned char nGuard;
    ModuleRange_1403DF170* pRange = g_0000000141D68230;
    if (!pRange)
    {
        nGuard = 0xEF;   // 0x68 encoded
    }
    else
    {
        const char* pFunction = reinterpret_cast<const char*>(&sub_000000014033F8A0);
        const bool bInside = pFunction < pRange->pBase + pRange->nSize && pFunction >= pRange->pBase;
        const unsigned char n = bInside ? 0x69 : 0x68;
        nGuard = Encode_1403DF170(n);
    }
    sub_0000000140078480(&nGuard);
    {
        unsigned char t = *(volatile unsigned char*)&nGuard;
        _addcarry_u8(0, t, 4, &t);
        _subborrow_u8(0, t, 4, &t);
        *(volatile unsigned char*)&nGuard = t;
    }
    sub_0000000140078490(&nGuard);
    const unsigned char* pNull = nullptr;
    if (Decode_140138250(nGuard) == g_0000000141D68208->nExpected)
        *(volatile const unsigned char*)pNull;
}

// 0x00000001403DF170
bool sub_00000001403DF170(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nLevelId, D2UnitStrc* pOwner, int nX, int nY, unsigned short nArg)
{
    if (nLevelId <= 0 || nLevelId >= GetTables(pGame->nItemsTxtVersion)->nLevelsRecords)
    {
        sub_0000000140BD1C10("\"Desecrate\"", 4, "<>", 0, "Failed to spawn herald because the region's level id was invalid. Region level id: %d", nLevelId);
        return false;
    }
    Region_1403DF170* pRegion = pGame->pRegions[nLevelId];
    if (!pRegion)
    {
        sub_0000000140BD1C10("\"Desecrate\"", 4, "<>", 0, "Failed to spawn herald because the region pointer was invalid. Region level id: %d", nLevelId);
        return false;
    }
    if (!pRegion->bActive)
        return false;
    const int nSlot = sub_00000001403DDAC0(pGame);
    if (!sub_00000001403DDB40(pGame, pRegion->tSlots, Param2_1403DDB40{ nSlot }))
        return false;

    Element_1403DFCA0 tEntry;
    int nLevel;
    if (pRoom && (nLevel = pRoom->data->pLevel->nLevelId) > 0 && nLevel < GetTables(pGame->nItemsTxtVersion)->nLevelsRecords && nLevel == nLevelId)
    {
        bool bValid = true;
        const int nUnitId = sub_00000001403DEE80(pGame, nLevelId, pOwner, nX, nY, nSlot, &bValid);
        if (nUnitId != -1)
        {
            tEntry.nKind = 3;
            tEntry.nUnitId = nUnitId;
        }
        else
        {
            if (!bValid)
                return false;
            tEntry.nUnitId = -1;
            tEntry.nKind = 1;
        }
    }
    else
    {
        tEntry.nUnitId = -1;
        tEntry.nKind = 1;
    }
    tEntry.nArg = nArg;
    tEntry.nSlot = nSlot;
    sub_00000001403DFCA0(&pRegion->tHeralds, &tEntry);

    Packet_1403DF170 tPacket = {};
    tPacket.nHeader = 0x5A;
    tPacket.nType = 0x19;
    tPacket.nLevelId = nLevelId;
    CheckSendFunction_1403DF170();
    for (D2ClientStrc* pClient = pGame->pClientList; pClient; pClient = pClient->pNext)
    {
        if (sub_000000014033F8B0(pClient))
            sub_000000014033F8A0(pClient, &tPacket);
    }
    return true;
}
