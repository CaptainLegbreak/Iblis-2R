// iblis: std:c++17
// Opens a townsperson's hire screen for a client: when the townsperson hires out mercenaries and the player has done
// its quest (or passes its level check), sends the screen packet and one packet for each mercenary still to be had.
#include "D2Assert.h"


static __forceinline int VanishingLoop(int n) { int r = 0; for (int i = 0; i < n; ++i) r += i; return r; }
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
template<class T> struct ArgClass_E { T n; __forceinline ArgClass_E(const ArgClass_E& o) : n(o.n) {} };
template<class T> __forceinline T ArgCopy_E(const T& r) { return ArgClass_E<T>((const ArgClass_E<T>&)r).n; }
template<class T> __forceinline T ArgValue_E(T v) { return v; }
template<class T> struct Par_E { T n; __forceinline Par_E(T x) : n(x) {} };
template<class T> __forceinline T SampleA_E(const T& r) { const T n = r; _ReadWriteBarrier(); return n; }
template<class T> __forceinline T SampleB_E(const T& r) { _ReadWriteBarrier(); return r; }
struct StringRange_14035EB80
{
    const char* pBegin;
    const char* pEnd;
};
struct IEventSink_14035EB80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_14035EB80* pName);
};
extern char g_0000000141A04A30[];   // 0x0000000141A04A30

struct StatList;
struct StatRecord;
struct D2UnitStrc;
struct D2MercDataStrc
{
    unsigned short nName;                   // 0x00
    int nSeed;                              // 0x04
    int bHired;                             // 0x08
    int bAvailable;                         // 0x0C
};
struct MercSpan
{
    D2MercDataStrc* p;                      // 0x00
    unsigned long long n;                   // 0x08
};
struct D2NpcRecordStrc
{
    short nNPC;                             // 0x00
    char unk0x02[0x16];
    MercSpan tMercs;                        // 0x18
    char unk0x28[0x50];
};
struct NpcSpan
{
    D2NpcRecordStrc* p;                     // 0x00
    unsigned long long n;                   // 0x08
};
struct D2GameStrc
{
    char unk0x00[0x104];
    unsigned char nSlot;                    // 0x104
    char unk0x105;
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x3731];
    NpcSpan tNpcs;                          // 0x3838
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x008[0x80];
    StatList* stats;                        // 0x088
    char unk0x090[0x12D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2ClientStrc
{
    int nClientId;                          // 0x000
    char pad004[0x298];
    int nUnitType;                          // 0x29C
    int nUnitId;                            // 0x2A0
    char pad2A4[0x04];
    D2UnitStrc* pPlayer;                    // 0x2A8
    char pad2B0[0x30];
    D2GameStrc* pGame;                      // 0x2E0
    char pad2E8[0x228];
    unsigned int dwFlags;                   // 0x510
};
struct D2BitBufferStrc
{
    unsigned char* pBuffer;                 // 0x00
};
// What each townsperson offers.
struct Row
{
    short id;                               // 0x00
    char unk0x02[0x5];
    unsigned char bMercenaries;             // 0x07
    char unk0x08[0x8];
    unsigned char nQuest;                   // 0x10
    unsigned char nLevel;                   // 0x11
    char unk0x12[0xA];
};
extern Row g_00000001419EEB50[43];   // 0x00000001419EEB50
struct Record_1402B5C90
{
    char unk0x00[0x14C];
    unsigned short wFirst;                  // 0x14C
    unsigned short wLast;                   // 0x14E
};
#pragma pack(push, 1)
struct D2GSPacketSrv4F
{
    unsigned char nHeader;                  // 0x00
};
struct D2GSPacketSrv4E
{
    unsigned char nHeader;                  // 0x00
    unsigned short nName;                   // 0x01
    int nSeed;                              // 0x03
};
#pragma pack(pop)

// 0x000000014165ABB0
const unsigned int g_dwBitMasks[32] =
{
    0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80,
    0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
    0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000,
    0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000
};

struct Owner_1403BE520;
struct Request_1403BE520;
void sub_000000014035FA10(D2ClientStrc* pClient);   // 0x000000014035FA10
D2UnitStrc* sub_00000001403772D0(D2GameStrc* game, int type, int id);   // 0x00000001403772D0
D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nStatId);   // 0x00000001400F94C0
int sub_0000000140250F10(StatList* pStatList, int nLayerStat, StatRecord* pRecord);   // 0x0000000140250F10
int sub_00000001403BC910(D2GameStrc* pGame, D2UnitStrc* pNpc, int bTooLow);   // 0x00000001403BC910
void sub_00000001403BB960(Owner_1403BE520* pOwner, unsigned short nId, Request_1403BE520* pRequest);   // 0x00000001403BB960
Record_1402B5C90* sub_00000001402B5C90(unsigned char nVersion, int bHigh, int nId, int nLevel);   // 0x00000001402B5C90

template<class T>
inline void D2GAME_SendPacket(D2ClientStrc* pClient, const T& tPacket)
{
    D2_ASSERT(pClient);
    sub_000000014035FA10(pClient);
    StringRange_14035EB80 tRange = { reinterpret_cast<const char*>(&tPacket), reinterpret_cast<const char*>(&tPacket) + sizeof(tPacket) };
    reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(pClient->nClientId, &tRange);
}

__forceinline D2UnitStrc* CLIENTS_GetPlayerFromClient(D2ClientStrc* pClient)
{
    D2_ASSERT(pClient);
    if (pClient->dwFlags & 1)
        return pClient->pPlayer;
    if (!pClient->pPlayer)
        return nullptr;
    D2UnitStrc* pPlayer = sub_00000001403772D0(pClient->pGame, pClient->nUnitType, pClient->nUnitId);
    if (!pPlayer)
        pClient->pPlayer = nullptr;
    return pPlayer;
}

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    struct W_nBit_1 { int v; }; W_nBit_1 w_nBit; w_nBit.v = 16 * nQuest + nState; int& nBit = w_nBit.v;
    return (pQuestFlags->pBuffer[nBit >> 3] & g_dwBitMasks[nBit & 7]) != 0;
}

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nItemsTxtVersion, nStatId);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pStatList, (nStatId << 16) | nLayer, pRecord);
}

inline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    int nClassId = -1;
    if (pUnit)
        nClassId = pUnit->dwClassId;
    return nClassId;
}

inline Row* SUNITNPC_GetTableEntry(int nNpc)
{
    Row* pEntry = nullptr;
    { int i = 0; if ( i < 43) do
    {
        if (pEntry)
            break;
        if (g_00000001419EEB50[i].id == nNpc)
            pEntry = &g_00000001419EEB50[static_cast<unsigned int>(i)];
         ++i;
    } while ( i < 43); }
    return pEntry;
}

inline D2NpcRecordStrc* SUNITPROXY_GetNpcRecordFromClassId(D2GameStrc* pGame, short nNpc)
{
    D2NpcRecordStrc* pList = pGame->tNpcs.p;
    for (int i = 0; i < pGame->tNpcs.n; ++i)
    {
        if (pList[i].nNPC == nNpc)
            return &pList[i];
    }
    D2_ASSERT(nNpc);
    return nullptr;
}

// 0x00000001403BC4F0
void sub_00000001403BC4F0(D2GameStrc* pGame, D2ClientStrc* pClient, D2UnitStrc* pNpc)
{
    Row* pEntry = SUNITNPC_GetTableEntry(UNITS_GetClassId(pNpc));
    if (!pEntry || !pEntry->bMercenaries)
        return;


    if ((pEntry->nQuest) && (42 < (pEntry->nQuest) || !QUESTRECORD_GetQuestState(sub_000000014030DF30(pGame, CLIENTS_GetPlayerFromClient(pClient)), (pEntry->nQuest) - 1, 0)))
    {
        if (!pEntry->nLevel)
            return;

        int nLevel; nLevel = STATLIST_UnitGetStatValue(CLIENTS_GetPlayerFromClient(pClient), 12, 0);
        if (sub_00000001403BC910(pGame, pNpc, nLevel < pEntry->nLevel))
            return;
    }

    D2GSPacketSrv4F tOpen;
    tOpen.nHeader = 0x4F;
    D2GAME_SendPacket(pClient, tOpen);

    D2NpcRecordStrc* pNpcRecord = SUNITPROXY_GetNpcRecordFromClassId(pClient->pGame, UNITS_GetClassId(pNpc));
    if (!pNpcRecord)
        return;

    const int nNpcId = UNITS_GetClassId(pNpc);
    if (!pNpcRecord->tMercs.n)
        sub_00000001403BB960(reinterpret_cast<Owner_1403BE520*>(pClient->pGame), nNpcId, reinterpret_cast<Request_1403BE520*>(pNpcRecord));

    D2MercDataStrc* pMerc = pNpcRecord->tMercs.p;
    Record_1402B5C90* pHirelingTxt = sub_00000001402B5C90(pGame->nItemsTxtVersion, pGame->nItemsTxtVersion != 1, (short)nNpcId, pGame->nSlot);
    D2_ASSERT(pHirelingTxt);
    const int nCount = pHirelingTxt->wLast - pHirelingTxt->wFirst + 1;
    D2_ASSERT(nCount != -1);
    for (long long i = 0; i < nCount; ++i, ++pMerc)
    {
        if (pMerc->bAvailable && !pMerc->bHired)
        {
            D2GSPacketSrv4E tPacket;
            tPacket.nHeader = 0x4E;
            tPacket.nName = pMerc->nName;
            tPacket.nSeed = pMerc->nSeed;
            D2GAME_SendPacket(pClient, tPacket);
        }
    }
}
