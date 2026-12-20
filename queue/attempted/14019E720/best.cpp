#include "D2Assert.h"
struct Unit_14019E720 { char pad0[0x1BD]; unsigned char nVersion; };
struct Level_14019E720 { char pad0[0x1F8]; int nId; };
struct RoomEx_14019E720 { char pad0[0x90]; Level_14019E720* pLevel; };
struct D2ActiveRoomStrc { char pad0[0x18]; RoomEx_14019E720* pRoomEx; };
Unit_14019E720* sub_0000000140073B10(int nId);   // 0x0000000140073B10
// iblis: differs unit layout view
D2ActiveRoomStrc* UNITS_GetRoom(Unit_14019E720* pUnit);   // 0x000000014027EBF0
// iblis: differs unit layout view
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern unsigned char g_0000000141D67CD0;   // 0x0000000141D67CD0

struct D2DataTablesStrc;
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused08;
};
// iblis: differs each slot is 0x10 bytes (the index is scaled by 16)
extern D2DataTablesSlotStrc g_0000000141E14C40[4];   // 0x0000000141E14C40
struct Record14029FB60
{
    char data[0xF4];
    unsigned char nType;
    char pad[0x194 - 0xF5];
};
struct Tables14029FB60
{
    char _unk0x00[0x1480];
    Record14029FB60* pRecords;
    int nRecords;
};
Record14029FB60* sub_000000014029FB60(unsigned char nSlot, int nId);   // 0x000000014029FB60

struct TabEntry_14019E720
{
    unsigned char bInitialized;
    char pad1[3];
    int aIds[9];
    unsigned char aTypes[9];
    char pad31[3];
};
extern TabEntry_14019E720* g_0000000141E149A0;   // 0x0000000141E149A0
extern int g_0000000141E149A8;   // 0x0000000141E149A8

struct Button_14019E720
{
    int nId;
    unsigned char bEnabled;
};
extern Button_14019E720 g_0000000141D705F0[9];   // 0x0000000141D705F0
extern int g_0000000141D705EC;   // 0x0000000141D705EC
extern unsigned short* g_0000000141D705E0;   // 0x0000000141D705E0

struct TypeMask_14019E720
{
    unsigned short nWord;
    unsigned short nMask;
};
extern const TypeMask_14019E720 g_00000001419EFFE0[0x70];   // 0x00000001419EFFE0

static __forceinline unsigned char GetVersion_14019E720()
{
    if (sub_0000000140073B10(g_PlayerIndex))
    {
        Unit_14019E720* pUnit = sub_0000000140073B10(g_PlayerIndex);
        if (!pUnit)
            return 0;
        return pUnit->nVersion;
    }
    return g_0000000141D67CD0;
}

static __forceinline int GetCount_14019E720(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return ((Tables14029FB60*)g_0000000141E14C40[nVersion].pDataTables)->nRecords;
}

static __forceinline Record14029FB60* GetRecord_14019E720(unsigned char nVersion, int nId)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (nId > 0)
    {
        Tables14029FB60* pTables = (Tables14029FB60*)g_0000000141E14C40[nVersion].pDataTables;
        if (nId < pTables->nRecords)
            return &pTables->pRecords[nId];
    }
    return 0;
}

static __forceinline bool HasType_14019E720(unsigned char nType)
{
    D2_ASSERT(g_0000000141D705E0);
    D2_ASSERT(nType < 0x70);
    return (g_0000000141D705E0[g_00000001419EFFE0[nType].nWord] & g_00000001419EFFE0[nType].nMask) != 0;
}

// Fills the nine-button table for tab nTab: resolves each slot's type once, then lists the record id per type and whether it is not the current level.
// 0x000000014019E720
void sub_000000014019E720(void* pUnused, int nTab)
{
    unsigned char nVersion = GetVersion_14019E720();
    g_0000000141D705EC = 0;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(sub_0000000140073B10(g_PlayerIndex));
    int nLevel = pRoom ? pRoom->pRoomEx->pLevel->nId : 0;
    for (int i = 0; i < 9; ++i)
    {
        g_0000000141D705F0[i].nId = 0;
        g_0000000141D705F0[i].bEnabled = 0;
    }
    if (nTab > g_0000000141E149A8)
        return;

    if (!g_0000000141E149A0[nTab].bInitialized)
    {
        g_0000000141E149A0[nTab].bInitialized = 1;
        for (int i = 0; i < 9; ++i)
        {
            int nId = g_0000000141E149A0[nTab].aIds[i];
            if (nId < GetCount_14019E720(nVersion) && nId > 0)
            {
                Record14029FB60* pRecord = sub_000000014029FB60(nVersion, nId);
                if (pRecord && pRecord->nType != 0xFF && g_0000000141E149A0[nTab].aTypes[i] == 0xFF)
                    g_0000000141E149A0[nTab].aTypes[i] = pRecord->nType;
            }
        }
    }

    for (int i = 0; i < 9; ++i)
    {
        unsigned char nType = g_0000000141E149A0[nTab].aTypes[i];
        if (nType == 0xFF)
            continue;
        if (HasType_14019E720(nType))
        {
            for (int nId = 1; nId < GetCount_14019E720(nVersion); ++nId)
            {
                if (GetRecord_14019E720(nVersion, nId)->nType == nType)
                {
                    g_0000000141D705F0[g_0000000141D705EC].nId = nId;
                    g_0000000141D705F0[g_0000000141D705EC].bEnabled = nLevel != nId;
                    ++g_0000000141D705EC;
                    break;
                }
            }
        }
        else
        {
            for (int nId = 1; nId < GetCount_14019E720(nVersion); ++nId)
            {
                if (GetRecord_14019E720(nVersion, nId)->nType == nType)
                {
                    g_0000000141D705F0[g_0000000141D705EC].nId = nId;
                    g_0000000141D705F0[g_0000000141D705EC].bEnabled = 0;
                    ++g_0000000141D705EC;
                    break;
                }
            }
        }
    }
}
