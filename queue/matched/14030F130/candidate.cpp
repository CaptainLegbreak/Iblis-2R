#include "D2Assert.h"
#include <string.h>


struct Entry_1402EECC0
{
    int nSlot;                              // 0x00
    int nUnk04;                             // 0x04
    int nUnk08;                             // 0x08
    unsigned char nUnk0C;                   // 0x0C
};
struct Slot_1402EECC0
{
    char unk0x000[0x2E8];
    bool bListed;                           // 0x2E8
    char unk0x2E9[0x9E8 - 0x2E9];
    int nUnk9E8;                            // 0x9E8
};
struct Owner_1402EECC0
{
    char unk0x0000[0x104];
    unsigned char nDifficulty;                // 0x0104: the difficulty
    char unk0x0105;
    unsigned char nItemsTxtVersion;              // 0x0106
    char unk0x0107[0x1D0 - 0x107];
    Slot_1402EECC0* apSlots[0xACA];         // 0x01D0
    Entry_1402EECC0* pEntries;              // 0x5820
    unsigned long long nEntries;            // 0x5828
};
struct Target_140313930
{
    int nId;                                // 0x000
    char unk0x004[0x2B0 - 4];
    Owner_1402EECC0* pSession;              // 0x2B0: the client's game
};
struct StringRange_140313930
{
    const char* pBegin;                     // 0x00
    const char* pEnd;                       // 0x08
};
struct IEventSink_140313930
{
    virtual void S0();
    virtual void S1();
    virtual void S2();
    virtual void S3();
    virtual void S4();
    virtual void Send(int nId, StringRange_140313930* pRange);
};
extern char g_0000000141915830[];   // 0x0000000141915830

struct List_14030F130
{
    Entry_1402EECC0* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
    __forceinline Entry_1402EECC0* begin() { return pData; }
    __forceinline Entry_1402EECC0* end() { return pData + nCount; }
};
struct Record14029FB60
{
    char unk0x00[0x18];
    short nMonLvl[3];                       // 0x18: a level's monster level for each difficulty
    short nMonLvlEx[3];              // 0x1E
};

#pragma pack(push, 1)
struct Row_14030F130
{
    unsigned char nUnk00;                   // 0x00
    unsigned char nUnk01;                   // 0x01
    unsigned short nLevelId;                // 0x02
    unsigned short nUnk04;                  // 0x04
    unsigned short nMonsterLevel;           // 0x06
};
struct D2GSPacketSrv70
{
    unsigned char nHeader;                  // 0x00
    unsigned char nCount;                   // 0x01
    unsigned short nPart;                   // 0x02
    unsigned short nParts;                  // 0x04
    Row_14030F130 aRows[63];                // 0x06
};
#pragma pack(pop)

Record14029FB60* sub_0000000140257E10(unsigned char nSlot, int nId);   // 0x0000000140257E10
int sub_00000001402EB4E0(Owner_1402EECC0* pOwner, int nSlot, int nLevel);   // 0x00000001402EB4E0
void sub_00000001403147B0(Target_140313930* pTarget);   // 0x00000001403147B0

__forceinline Owner_1402EECC0* CLIENTS_GetGame(Target_140313930* pClient)
{
    D2_ASSERT(pClient);
    return pClient->pSession;
}
__forceinline int LEVELS_GetMonsterLevel(unsigned char nVersion, int nLevelId, unsigned char nDifficulty, int bExpansion)
{
    if (nDifficulty >= 3)
        return 1;
    Record14029FB60* pRecord = sub_0000000140257E10(nVersion, nLevelId);
    if (!pRecord)
        return 1;
    if (bExpansion)
        return pRecord->nMonLvlEx[nDifficulty];
    return pRecord->nMonLvl[nDifficulty];
}
__forceinline int GAME_GetMonsterLevel(Owner_1402EECC0* pGame, int nLevelId, unsigned char nDifficulty, int bExpansion)
{
    const int nLevel = LEVELS_GetMonsterLevel(pGame->nItemsTxtVersion, nLevelId, nDifficulty, bExpansion);
    return sub_00000001402EB4E0(pGame, nLevelId, nLevel);
}
 
__forceinline bool IsListed_1402EECC0(Owner_1402EECC0* pOwner, int nSlot)
{
    for (Entry_1402EECC0* pEntry = pOwner->pEntries; pEntry != pOwner->pEntries + pOwner->nEntries; ++pEntry)
    {
        if (pEntry->nSlot == nSlot)
            return true;
    }
    return false;
}
__forceinline int GetSlotValue_14030F130(Owner_1402EECC0* pOwner, int nSlot)
{
    Slot_1402EECC0* pSlot = pOwner->apSlots[nSlot];
    if (!pSlot)
        return 0;
    const bool bListed = IsListed_1402EECC0(pOwner, nSlot);
    if (bListed != pSlot->bListed || !bListed)
        return 0;
    return pSlot->nUnk9E8;
}
__forceinline void D2GAME_PACKETS_Send(Target_140313930* pTarget, const void* pPacket, const void* pEnd)
{
    sub_00000001403147B0(pTarget);
    StringRange_140313930 tRange = { (const char*)pPacket, (const char*)pEnd };
    reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pTarget->nId, &tRange);
}

// Tells a client the levels on the game's list, 63 to a packet.
// 0x000000014030F130
void sub_000000014030F130(Target_140313930* pClient)
{
    Owner_1402EECC0* pGame = CLIENTS_GetGame(pClient);
    D2GSPacketSrv70 tPacket;
    memset(tPacket.aRows, 0, sizeof(tPacket.aRows));
    tPacket.nHeader = 0x70;
    const int nLast = (int)pGame->nEntries - 1;
    tPacket.nCount = 0;
    tPacket.nParts = (unsigned short)((nLast > 0 ? nLast : 0) / 63u + 1);
    tPacket.nPart = 1;
    unsigned int nRow = 0;
    for (const Entry_1402EECC0& tEntry : *reinterpret_cast<List_14030F130*>(&pGame->pEntries))
    {
        tPacket.aRows[nRow].nLevelId = (unsigned short)tEntry.nSlot;
        tPacket.aRows[nRow].nUnk04 = (unsigned short)tEntry.nUnk04;
        tPacket.aRows[nRow].nMonsterLevel = GAME_GetMonsterLevel(pGame, tEntry.nSlot, pGame->nDifficulty, pGame->nItemsTxtVersion != 1);
        tPacket.aRows[nRow].nUnk00 = tEntry.nUnk0C;
        tPacket.aRows[nRow].nUnk01 = (unsigned char)GetSlotValue_14030F130(pGame, tEntry.nSlot);
        ++nRow;
        ++tPacket.nCount;
        if (nRow >= 63)
        {
            D2GAME_PACKETS_Send(pClient, &tPacket, &tPacket.aRows[nRow]);
            memset(tPacket.aRows, 0, sizeof(tPacket.aRows));
            tPacket.nCount = 0;
            nRow = 0;
            ++tPacket.nPart;
        }
    }
    D2GAME_PACKETS_Send(pClient, &tPacket, &tPacket.aRows[nRow]);
}
