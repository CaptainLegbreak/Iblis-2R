#include "D2Assert.h"
struct Unit_140163200 { char pad0[0x1BD]; unsigned char nVersion; };
struct Level_140163200 { char pad0[0x1F8]; int nId; };
struct RoomEx_140163200 { char pad0[0x90]; Level_140163200* pLevel; };
struct D2ActiveRoomStrc { char pad0[0x18]; RoomEx_140163200* pRoomEx; };
Unit_140163200* sub_000000014006B290(int nId);   // 0x000000014006B290
// iblis: differs unit layout view
D2ActiveRoomStrc* UNITS_GetRoom(Unit_140163200* pUnit);   // 0x0000000140237CA0
// iblis: differs unit layout view
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern unsigned char g_0000000141C78ABF;   // 0x0000000141C78ABF

struct D2DataTablesStrc;
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused08;
};
// iblis: differs each slot is 0x10 bytes (the index is scaled by 16)
extern D2DataTablesSlotStrc g_0000000141D259C0[4];   // 0x0000000141D259C0
struct Record14029FB60
{
    char data[0xF4];
    unsigned char nType;
    char pad[0x194 - 0xF5];
};
struct Tables140257E10
{
    char _unk0x00[0x1480];
    Record14029FB60* pRecords;
    int nRecords;
};
Record14029FB60* sub_0000000140257E10(unsigned char nSlot, int nId);   // 0x0000000140257E10

struct TabEntry_140163200
{
    unsigned char bInitialized;
    char pad1[3];
    int aIds[9];
    unsigned char aTypes[9];
    char pad31[3];
};
extern TabEntry_140163200* g_0000000141D25720;   // 0x0000000141D25720
extern int g_0000000141D25728;   // 0x0000000141D25728

struct Button_140163200
{
    int nId;
    unsigned char bEnabled;
};
extern Button_140163200 g_0000000141C813F0[9];   // 0x0000000141C813F0
extern int g_0000000141C813E4;   // 0x0000000141C813E4
extern unsigned short* g_0000000141C813D8;   // 0x0000000141C813D8

struct TypeMask_140163200
{
    unsigned short nWord;
    unsigned short nMask;
};
extern const TypeMask_140163200 g_0000000141900F70[0x70];   // 0x0000000141900F70

static __forceinline unsigned char GetVersion_140163200()
{
    if (sub_000000014006B290(g_PlayerIndex))
    {
        Unit_140163200* pUnit = sub_000000014006B290(g_PlayerIndex);
        if (!pUnit)
            return 0;
        return pUnit->nVersion;
    }
    return g_0000000141C78ABF;
}

static __forceinline int GetCount_140163200(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return ((Tables140257E10*)g_0000000141D259C0[nVersion].pDataTables)->nRecords;
}

static __forceinline Record14029FB60* GetRecord_140163200(unsigned char nVersion, int nId)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (nId > 0)
    {
        Tables140257E10* pTables = (Tables140257E10*)g_0000000141D259C0[nVersion].pDataTables;
        if (nId < pTables->nRecords)
            return &pTables->pRecords[nId];
    }
    return 0;
}

static __forceinline bool HasType_140163200(unsigned char nType)
{
    D2_ASSERT(g_0000000141C813D8);
    D2_ASSERT(nType < 0x70);
    return (g_0000000141C813D8[g_0000000141900F70[nType].nWord] & g_0000000141900F70[nType].nMask) != 0;
}

// Fills the nine-button table for tab nTab: resolves each slot's type once, then lists the record id per type and whether it is not the current level.
// 0x0000000140163200
void sub_0000000140163200(void* pUnused, int nTab)
{
    unsigned char nVersion = GetVersion_140163200();
    g_0000000141C813E4 = 0;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(sub_000000014006B290(g_PlayerIndex));
    int nLevel = pRoom ? pRoom->pRoomEx->pLevel->nId : 0;
    for (int i = 0; i < 9; ++i)
    {
        g_0000000141C813F0[i].nId = 0;
        g_0000000141C813F0[i].bEnabled = 0;
    }
    if (nTab > g_0000000141D25728)
        return;

    if (!g_0000000141D25720[nTab].bInitialized)
    {
        g_0000000141D25720[nTab].bInitialized = 1;
        for (int i = 0; i < 9; ++i)
        {
            int nId = g_0000000141D25720[nTab].aIds[i];
            if (nId < GetCount_140163200(nVersion) && nId > 0)
            {
                Record14029FB60* pRecord = sub_0000000140257E10(nVersion, nId);
                if (pRecord && pRecord->nType != 0xFF && g_0000000141D25720[nTab].aTypes[i] == 0xFF)
                    g_0000000141D25720[nTab].aTypes[i] = pRecord->nType;
            }
        }
    }

    for (int i = 0; i < 9; ++i)
    {
        unsigned char nType = g_0000000141D25720[nTab].aTypes[i];
        if (nType == 0xFF)
            continue;
        if (HasType_140163200(nType))
        {
            for (int nId = 1; nId < GetCount_140163200(nVersion); ++nId)
            {
                if (GetRecord_140163200(nVersion, nId)->nType == nType)
                {
                    g_0000000141C813F0[g_0000000141C813E4].nId = nId;
                    g_0000000141C813F0[g_0000000141C813E4].bEnabled = nLevel != nId;
                    ++g_0000000141C813E4;
                    break;
                }
            }
        }
        else
        {
            for (int nId = 1; nId < GetCount_140163200(nVersion); ++nId)
            {
                if (GetRecord_140163200(nVersion, nId)->nType == nType)
                {
                    g_0000000141C813F0[g_0000000141C813E4].nId = nId;
                    g_0000000141C813F0[g_0000000141C813E4].bEnabled = 0;
                    ++g_0000000141C813E4;
                    break;
                }
            }
        }
    }
}
