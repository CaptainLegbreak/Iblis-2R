// Hires the chosen mercenary: checks the price, asks the server, closes the list and opens the waiting line.
#include "D2Assert.h"
extern "C" unsigned long long strlen(const char*);
#pragma intrinsic(strlen)
extern "C" void* memcpy(void*, const void*, unsigned long long);   // 0x00000001414E2EA0

// One line of a dialog.
struct DialogLine_140164DD0
{
    char szText[0x78];                      // 0x00
    int n78;                                // 0x78
    int n7C;                                // 0x7C
    void* pfnAction;                        // 0x80
    int n88;                                // 0x88
};
struct Request_140164DD0
{
    char pad00[0x18];
    int nActions;                           // 0x18
    int nLines;                             // 0x1C
    char pad20[0x10];
    DialogLine_140164DD0 aLines[10];        // 0x30
};
Request_140164DD0* sub_0000000140164DD0(int nX, int nY, void* pfnCancel, void* pArg4, int nFlag);   // 0x0000000140164DD0
// iblis: differs it returns the dialog that it opens
void* sub_0000000140477C70(unsigned short wKey, void* pDefault);   // 0x0000000140477C70
extern void* g_00000001419018F8;   // 0x00000001419018F8

inline const char* GetText(unsigned short wKey)
{
    return static_cast<const char*>(sub_0000000140477C70(wKey, g_00000001419018F8));
}
// Copies as much of a text as fits, and ends it.
__forceinline void CopyText(char* szOut, const char* szText, unsigned long long nMax)
{
    const unsigned long long nText = strlen(szText);
    const unsigned long long nLength = nText < nMax ? nText : nMax;
    memcpy(szOut, szText, nLength);
    szOut[nLength] = 0;
}
// Adds a line to a dialog; a line with an action can be chosen.
__forceinline void AddLine(Request_140164DD0* pDialog, const char* szText, int n7C, int n78, void* pfnAction, int bAction)
{
    const int n = pDialog->nLines++;
    pDialog->aLines[n].n78 = n78;
    pDialog->aLines[n].n7C = n7C;
    pDialog->aLines[n].pfnAction = pfnAction;
    pDialog->aLines[n].n88 = bAction;
    CopyText(pDialog->aLines[n].szText, szText, 0x77);
    pDialog->aLines[n].szText[0x77] = 0;
    if (bAction)
        ++pDialog->nActions;
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Buffer_1405E7EA0;
struct UI;
extern void* g_0000000141DEBD58;   // 0x0000000141DEBD58
extern void* g_0000000141DEBE58;   // 0x0000000141DEBE58
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

void sub_000000014014ED20(void* pContext, void* pUnused, unsigned long long* pValue);   // 0x000000014014ED20
// iblis: differs the map under the plain pointer that the other users of this dialog have
unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0

struct Event_140145820
{
    unsigned long long nManager;        // 0x00
    unsigned long long nEvent;          // 0x08
    void* pData;                        // 0x10
    bool bOwned;                        // 0x18
};

// The part of the UI's vtable this function uses.
struct Receiver_140145820
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140145820* pEvent);
};

// FNV-1a of a name whose first character the compiler hashed at build time.
static __forceinline unsigned long long HashName_140145820(const char* szName)
{
    return sub_000000014005FAB0(szName + 1, (0xcbf29ce484222325ull ^ (unsigned char)*szName) * 0x100000001b3ull);
}

extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();

struct Unit;
struct Unit_140145820
{
    char pad00[8];
    int nId;                                // 0x08
};
// the client's units: one hash table of 128 lists for each unit type
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline Unit* CLIENT_FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
extern int g_PlayerIndex;   // 0x0000000141DD2314
Unit* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
inline Unit_140145820* GetPlayer() { return reinterpret_cast<Unit_140145820*>(sub_000000014006B290(g_PlayerIndex)); }

// A mercenary on offer.
struct Slot_1400E2E50
{
    unsigned short nId;                     // 0x00
    int nValue;                             // 0x04
    int bUsed;                              // 0x08
    int unk0x0C;
};
extern Slot_1400E2E50 g_0000000141DEBC4C[10];   // 0x0000000141DEBC4C
extern int g_0000000141DEBBE0;   // 0x0000000141DEBBE0
extern int g_0000000141DEBBE4;   // 0x0000000141DEBBE4
extern unsigned short g_0000000141DD23AC;   // 0x0000000141DD23AC
extern unsigned char g_0000000141C79044;   // 0x0000000141C79044
// iblis: differs the difficulty, a number of 0 to 2
struct Settings_077F30
{
    char pad000[0x5C];
    unsigned char n5C;                      // 0x05C
};
extern Settings_077F30* clock;   // 0x0000000141D22448
inline int GAME_IsExpansion()
{
    if (clock)
        return clock->n5C != 1;
    return 1;
}
struct Record_14026DDF0
{
    char pad00[0xC];
    int nAct;                               // 0x0C
};
Record_14026DDF0* sub_000000014026DDF0(unsigned char nVersion, int bHigh, unsigned short nLevel);   // 0x000000014026DDF0
struct D2MercInitStrc
{
    int nId;                                // 0x00
    int nLevel;                             // 0x04
    int nHitpoints;                         // 0x08
    int nStrength;                          // 0x0C
    int nDexterity;                         // 0x10
    int nGold;                              // 0x14
    int nExperience;                        // 0x18
    int nDefense;                           // 0x1C
    int nMinDamage;                         // 0x20
    int nMaxDamage;                         // 0x24
    int n28;                                // 0x28
    unsigned short nFlags;                  // 0x2C
};
struct D2UnitStrc;
int MONSTERS_HirelingInit(int bExpansion, D2UnitStrc* pPlayer, int nSeed, int nAct, int nDifficulty, D2MercInitStrc* pInit);   // 0x000000014028B6B0
// iblis: differs the callee reads only the low byte of the act; this caller passes it as a whole number

// A pet of a player.
struct sub_0000000140C6D100_Link
{
    char unk0x00[4];
    int nType;                              // 0x04
    unsigned int dwUnitId;                  // 0x08
    unsigned int dwOwnerId;                 // 0x0C
    char unk0x10[0x20];
    sub_0000000140C6D100_Link* pNext;       // 0x30
};
extern sub_0000000140C6D100_Link* g_0000000141DEAAD0;   // 0x0000000141DEAAD0
inline unsigned int FindPet(Unit_140145820* pOwner, int nType)
{
    if (!pOwner)
        return 0xFFFFFFFFu;
    sub_0000000140C6D100_Link* pLink = g_0000000141DEAAD0;
    const unsigned int nOwner = pOwner->nId;
    while (pLink)
    {
        if (pLink->nType == nType && pLink->dwOwnerId == nOwner)
            return pLink->dwUnitId;
        pLink = pLink->pNext;
    }
    return 0xFFFFFFFFu;
}

struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
bool sub_0000000140144A60(D2CoordStrc* pCoords);   // 0x0000000140144A60
bool sub_00000001401455C0();   // 0x00000001401455C0
// Opens an empty dialog over the character that the player talks to.
inline Request_140164DD0* OpenAtCharacter(void* pfnCancel, void* pArg4)
{
    D2CoordStrc tAt = {};
    sub_0000000140144A60(&tAt);
    return sub_0000000140164DD0(tAt.nX, tAt.nY, pfnCancel, pArg4, 0);
}
extern void* g_0000000141DEBD38;   // 0x0000000141DEBD38
extern unsigned int g_0000000141DEBD18;   // 0x0000000141DEBD18
extern unsigned int g_0000000141DEBD1C;   // 0x0000000141DEBD1C
extern int g_0000000141DEBC34;   // 0x0000000141DEBC34
void sub_0000000140120D50(void* pPacket, int nSize);   // 0x0000000140120D50

// The packet is built in a plain array of bytes.
__forceinline void SendHire(unsigned char nId, int nNpc, int nHire, int nGold, unsigned int nPet)
{
    unsigned char aPacket[17];
    aPacket[0] = nId;
    *reinterpret_cast<int*>(&aPacket[1]) = nNpc;
    *reinterpret_cast<int*>(&aPacket[5]) = nHire;
    *reinterpret_cast<int*>(&aPacket[9]) = nGold;
    *reinterpret_cast<unsigned int*>(&aPacket[13]) = nPet;
    sub_0000000140120D50(aPacket, sizeof(aPacket));
}
inline void CloseWaiting()
{
    sub_0000000140B3AC60()->Free(g_0000000141DEBE58);
    g_0000000141DEBE58 = nullptr;
    unsigned long long nValue = 0;
    sub_000000014014ED20(g_0000000141E076B0, nullptr, &nValue);
}
__forceinline void CloseHirePanel()
{
    unsigned long long nEvent = HashName_140145820("ClosePanel");
    unsigned long long nManager = HashName_140145820("PanelManager");
    Event_140145820 tEvent;
    tEvent.pData = nullptr;
    tEvent.bOwned = true;
    tEvent.nManager = nManager;
    tEvent.nEvent = nEvent;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), "HireMenuPanel", sizeof("HireMenuPanel"));
    tEvent.bOwned = true;
    Receiver_140145820* pReceiver = reinterpret_cast<Receiver_140145820*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(&tEvent);
    if (tEvent.pData)
        reinterpret_cast<IAllocator_415AEB00*>((char*)&g_0000000141998D18)->Free(tEvent.pData);
}

// 0x0000000140145820
void sub_0000000140145820(unsigned char nVersion)
{
    if (!CLIENT_FindUnit(g_0000000141DEBBE0, 1))
        return;
    Slot_1400E2E50* const pOffer = &g_0000000141DEBC4C[g_0000000141DEBBE4];
    const int bExpansion = GAME_IsExpansion();
    Unit_140145820* const pPlayer = GetPlayer();
    const unsigned char nDifficulty = g_0000000141C79044;
    Record_14026DDF0* const pHireling = sub_000000014026DDF0(nVersion, bExpansion, pOffer->nId);
    const unsigned int nPet = FindPet(GetPlayer(), 7);
    if (!pHireling)
        return;
    D2MercInitStrc atInit[1];
#define tInit atInit[0]
    if (!MONSTERS_HirelingInit(bExpansion, reinterpret_cast<D2UnitStrc*>(pPlayer), pOffer->nValue, pHireling->nAct - 1, nDifficulty, &tInit))
        return;
    g_0000000141DD23AC = pOffer->nId;
    SendHire(54, g_0000000141DEBBE0, pOffer->nId, tInit.nGold, nPet);
    if (g_0000000141DEBD58)
    {
        CloseWaiting();
        g_0000000141DEBD58 = nullptr;
    }
    CloseHirePanel();
    g_0000000141DEBC34 = 7;
    g_0000000141DEBD38 = OpenAtCharacter(sub_00000001401455C0, nullptr);
    g_0000000141DEBD18 = GetTickCount() + 60000;
    g_0000000141DEBD1C = 0;
    const char* const szText = GetText(0xD19);
    AddLine(static_cast<Request_140164DD0*>(g_0000000141DEBD38), szText, 0, 1, nullptr, 0);
}
