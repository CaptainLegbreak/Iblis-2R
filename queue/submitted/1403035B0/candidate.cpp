// iblis: std:c++17
#include "D2Assert.h"
#include <algorithm>
#include <cstring>

struct D2GameStrc;
struct D2ClientStrc;
struct D2UnitStrc;
struct D2PlayerDataStrc
{
    char unk0x00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};
struct D2StatListStrc
{
    char unk0x000[0x1C];
    int dwFlags;                            // 0x01C
    char unk0x020[0xAF0 - 0x20];
    unsigned int StatFlags[6];              // 0xAF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                               // 0x00C
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char unk0x018[0x88 - 0x18];
    D2StatListStrc* stats;                  // 0x088
    char unk0x090[0x124 - 0x90];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x1BD - 0x12C];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2InventoryStrc
{
    unsigned int dwSignature;               // 0x00
    char unk0x04[0x40 - 0x04];
    D2UnitStrc* pCursorItem;                // 0x40
};
struct D2DataTablesStrc
{
    char unk0x000[0x298];
    int nStatesTxtRecordCount;              // 0x298
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct IAllocator_415AEB00
{
    virtual void Slot00();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot10();
    virtual void Slot18();
    virtual void Free(void* pMemory);       // 0x20
};
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0

#pragma pack(push, 1)
struct D2GSPacketCltUseObject
{
    unsigned char nHeader;                  // 0x00
    unsigned char nUnitType;                // 0x01
    unsigned short nMessage;                // 0x02
    int nUnitId;                            // 0x04
};
struct NpcMessage_1403035B0
{
    unsigned char nMenu;                    // 0x00
    unsigned char unk0x01;
    unsigned short nMessage;                // 0x02
};
struct NpcMessages_1403035B0
{
    unsigned char nCount;                   // 0x00
    unsigned char unk0x01;
    NpcMessage_1403035B0 aMessages[8];      // 0x02
};
struct D2GSPacketSrv27
{
    unsigned char nHeader;                  // 0x00
    unsigned char nUnitType;                // 0x01
    int dwUnitGUID;                            // 0x02
    NpcMessages_1403035B0 tMessageList;        // 0x06
};
#pragma pack(pop)
struct Node_140296930
{
    unsigned short nMessage;                // 0x00
    unsigned char unk0x02[2];
    unsigned char nMenu;                    // 0x04
    Node_140296930* pNext;                  // 0x08
};
struct List_140296930
{
    short nCount;                           // 0x00
    char unk0x02[0x06];
    Node_140296930* pHead;                  // 0x08
};

void* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
// noalias (non-original): link-time code generation knew that it keeps no pointer to the packet.
__declspec(noalias) int sub_0000000140303030(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2GSPacketCltUseObject* pPacket);   // 0x0000000140303030
D2UnitStrc* sub_0000000140377F60(D2UnitStrc* pUnit, int nUnitId);   // 0x0000000140377F60
void sub_000000014031B340(D2UnitStrc* pClient, D2UnitStrc* pPlayer, D2UnitStrc* pTarget, void* pExtra);   // 0x000000014031B340
void sub_0000000140296930(List_140296930* pList);   // 0x0000000140296930
void sub_000000014031C790(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nNpcGUID, unsigned short nMessage);   // 0x000000014031C790

inline int UNITS_CheckFlagEx(D2UnitStrc* pUnit, unsigned int nFlag)
{
    if (!pUnit)
        return 0;
    return (pUnit->dwFlagEx & nFlag) != 0;
}
inline int UNITS_CheckSecondaryFlag(D2UnitStrc* pUnit, unsigned int nFlag)
{
    if (!pUnit)
        return 0;
    return (pUnit->secondaryFlags & nFlag) != 0;
}
inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}
inline int UNITS_GetClassId(D2UnitStrc* pUnit) { return pUnit ? pUnit->dwClassId : -1; }
inline int SUNIT_Type(D2UnitStrc* pUnit) { const int nType = pUnit->dwUnitType; return nType; }
inline bool Same(const unsigned short& a, const unsigned short& b) { return a == b; }
inline int UNITS_GetMode(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->mode;
}
inline int UNITS_IsDead(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 1;
    if (UNITS_CheckFlagEx(pUnit, 0x10000))
        return 1;
    switch (UNITS_GetUnitType(pUnit))
    {
    case 0:
        switch (UNITS_GetMode(pUnit))
        {
        case 0:
        case 0x11:
            return 1;
        }
        return 0;
    case 1:
        switch (UNITS_GetMode(pUnit))
        {
        case 0:
        case 0xC:
            return 1;
        }
        return 0;
    }
    if (UNITS_CheckSecondaryFlag(pUnit, 0x4000000))
        return 1;
    return 0;
}
inline D2UnitStrc* INVENTORY_GetCursorItem(D2InventoryStrc* pInventory)
{
    if (!pInventory || pInventory->dwSignature != 0x1020304)
        return nullptr;
    return pInventory->pCursorItem;
}
template <int N>
inline bool HasState(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return false;
    }
    const unsigned char nVersion = pUnit->nItemsTxtVersion;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables->nStatesTxtRecordCount > N && pUnit->stats && pUnit->stats->dwFlags < 0
        && (pUnit->stats->StatFlags[N / 32] & (1 << (N % 32)));
}
inline D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer)
{
    if (pPlayer->dwUnitType == 0) return pPlayer->pPlayerData->pClient; return nullptr;
}
inline List_140296930* NPCMSG_CreateList()
{
    sub_000000014075F1C0();
    void* pMemory = reinterpret_cast<IAllocator_415AEB00*>((char*)&allocator)->Allocate(sizeof(List_140296930), 16);
    memset(pMemory, 0, sizeof(List_140296930));
    List_140296930* pList = (List_140296930*)pMemory;
    pList->pHead = nullptr;
    pList->nCount = 0;
    return pList;
}
inline void NPCMSG_FreeList(List_140296930* pList)
{
    sub_0000000140296930(pList);
    sub_000000014075F1C0();
    reinterpret_cast<IAllocator_415AEB00*>((char*)&allocator)->Free(pList);
}
inline void NPCMSG_CopyList(List_140296930* pList, NpcMessages_1403035B0* pMessages)
{
    memset(pMessages, 0, sizeof(NpcMessages_1403035B0));
    Node_140296930* pNode = pList->pHead;
    pMessages->nCount = (unsigned char)pList->nCount;
    for (int i = 0; pNode; pNode = pNode->pNext, ++i)
    {
        D2_ASSERT(i < 8);
        pMessages->aMessages[i].nMenu = pNode->nMenu;
        pMessages->aMessages[i].nMessage = pNode->nMessage;
    }
}
inline bool operator<(const NpcMessage_1403035B0& a, const NpcMessage_1403035B0& b)
{
    return a.nMenu == b.nMenu ? a.nMessage < b.nMessage : a.nMenu < b.nMenu;
}

inline NpcMessage_1403035B0* FindFirst(NpcMessage_1403035B0* pFirst, NpcMessage_1403035B0* pLast)
{
    if (pFirst == pLast)
        return pLast;
    NpcMessage_1403035B0* pFound = pFirst;
    for (++pFirst; pFirst != pLast; ++pFirst)
    {
        if (*pFirst < *pFound)
            pFound = pFirst;
    }
    return pFound;
}
inline NpcMessage_1403035B0* FindFirst2(NpcMessage_1403035B0* pFirst, NpcMessage_1403035B0* pLast)
{
    if (pFirst == pLast)
        return pLast;
    NpcMessage_1403035B0* pFound = pFirst;
    while (++pFirst != pLast)
        pFound = *pFirst < *pFound ? pFirst : pFound;
    return pFound;
}
inline NpcMessage_1403035B0* FindFirst3(NpcMessage_1403035B0* pFirst, NpcMessage_1403035B0* pLast)
{
    NpcMessage_1403035B0* pFound = pFirst;
    if (pFirst != pLast)
    {
        for (++pFirst; pFirst != pLast; ++pFirst)
            if (*pFirst < *pFound)
                pFound = pFirst;
    }
    return pFound;
}

// Client packet: the player heard what a townsperson had to say. It has to be the first message that the townsperson has for
// the player (some come in groups of which each will do); the quests then hear of it.
// 0x00000001403035B0
int sub_00000001403035B0(D2GameStrc* pGame, D2UnitStrc* pPlayer, const D2GSPacketCltUseObject* pPacket, int nSize)
{
    D2_ASSERT(nSize == sizeof(D2GSPacketCltUseObject));
    D2GSPacketCltUseObject tPacket; memcpy(&tPacket, pPacket, nSize);
    const unsigned char nType = tPacket.nUnitType; const unsigned short nMessage = tPacket.nMessage;
    if (nType != 2 || 0x4EC9 != nMessage)
    {
        if (UNITS_IsDead(pPlayer) || INVENTORY_GetCursorItem((D2InventoryStrc*)sub_0000000140236970(pPlayer)) || HasState<54>(pPlayer))
            return 1;
    }
    if (nType != 1)
        return sub_0000000140303030(pGame, pPlayer, &tPacket);
    D2UnitStrc* pNpc = sub_0000000140377F60(pPlayer, tPacket.nUnitId);
    if (!pNpc)
        return 1;
    List_140296930* pList = NPCMSG_CreateList();
    sub_000000014031B340((D2UnitStrc*)SUNIT_GetClientFromPlayer(pPlayer), pPlayer, pNpc, pList);
    D2GSPacketSrv27 tMenu;
    tMenu.nHeader = 0x27;
    tMenu.dwUnitGUID = pNpc->dwUnitId;
    tMenu.nUnitType = (unsigned char)UNITS_GetUnitType(pNpc);
    NPCMSG_CopyList(pList, &tMenu.tMessageList);
    NPCMSG_FreeList(pList);
    NpcMessage_1403035B0* pEnd = tMenu.tMessageList.aMessages + tMenu.tMessageList.nCount;
    NpcMessage_1403035B0* pFirst = FindFirst(tMenu.tMessageList.aMessages, pEnd);
    if (pFirst == pEnd || pFirst->nMenu != 0)
        return 1;
    bool bHeld = false;   // non-original: the flag set through a reference, which keeps its first value in a register
    bool& bValid = bHeld;
#define nClass UNITS_GetClassId(pNpc)

    const unsigned short nFirst = pFirst->nMessage;
    if (nFirst == nMessage)
        bValid = true;
    if (nClass == 266 || nClass == 377)
    {
        if ((nFirst == 59 || nFirst == 60) && (nMessage == 59 || nMessage == 60))
            bValid = true;
    }
    if (nClass == 266 || nClass == 377)
    {
        if ((nFirst == 61 || nFirst == 62 || nFirst == 63) && (nMessage == 61 || nMessage == 62 || nMessage == 63))
            bValid = true;
    }
    if (nClass == 331 && (nFirst == 187 || nFirst == 188 || nFirst == 189)
        && (nMessage == 187 || nMessage == 188 || nMessage == 189))
        bValid = true;
    if (nClass == 265 && nMessage == 126 && (nFirst == 123 || nFirst == 125))
        bValid = true;
    if (nClass == 244 && nMessage == 126 && nFirst == 125)
        bValid = true;
    if (!bValid)
        return 1;
    if (nClass == 265 && (nMessage == 123 || nMessage == 125))
        return 0;
    if (nClass == 244 && nMessage == 125)
        return 0;
    if ((nClass == 265 || nClass == 244) && nMessage == 126)
        sub_000000014031C790(pGame, pPlayer, tPacket.nUnitId, nFirst);
    sub_000000014031C790(pGame, pPlayer, tPacket.nUnitId, nMessage);
    return 0;
}
