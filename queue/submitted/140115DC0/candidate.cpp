// iblis: std:c++17
#include <new>

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0

// The rest of a name's FNV-1a hash, whose first character the compiler folds into the seed.
static __forceinline unsigned long long HashName(const char* szName)
{
    return sub_000000014005FAB0(szName + 1, (0xcbf29ce484222325ull ^ (unsigned char)*szName) * 0x100000001b3ull);
}

struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct Event_140C79500
{
    unsigned long long nManager;            // 0x00
    unsigned long long nEvent;              // 0x08
    void* pData;                            // 0x10
    bool bOwned;                            // 0x18
};
struct Manager_140115FF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140C79500* pEvent);
};
struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

extern int g_PlayerIndex;   // 0x0000000141DD2314
extern int g_00000001418E5488;   // 0x00000001418E5488
extern int g_00000001418E518C;   // 0x00000001418E518C
extern int g_0000000141DD2378;   // 0x0000000141DD2378
extern int g_0000000141DD2370;   // 0x0000000141DD2370
extern char g_0000000141DCF2EE;   // 0x0000000141DCF2EE
extern char g_0000000141DCF2EF;   // 0x0000000141DCF2EF
struct sub_000000014002F440_Element
{
    bool bEnabled;                          // 0x00
    bool bHeld;                             // 0x01
    char _unk0x02[0x0E];
};
extern sub_000000014002F440_Element g_0000000141D22FE0[];   // 0x0000000141D22FE0
void sub_00000001400E98D0(unsigned int nSlot);   // 0x00000001400E98D0

struct Object_140114C80;
void sub_0000000140114C80(Object_140114C80* pObject);   // 0x0000000140114C80
struct Unit_140067700
{
    int nType;                              // 0x00
    int nClass;                             // 0x04
    int nUnitId;                            // 0x08
};
struct UnitHashTable_140067470 { Unit_140067700* apFirst[128]; };
extern UnitHashTable_140067470 g_0000000141DCF710;   // 0x0000000141DCF710
Unit_140067700* sub_0000000140067470(Unit_140067700** ppTable, int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
void sub_0000000140120D50(void* pPacket, int nSize);   // 0x0000000140120D50
void sub_0000000140149800();   // 0x0000000140149800
void sub_00000001400F0A80();   // 0x00000001400F0A80
extern int g_0000000141DEAB28;   // 0x0000000141DEAB28
extern int g_0000000141DEAB30;   // 0x0000000141DEAB30
extern int g_0000000141DEAB48;   // 0x0000000141DEAB48
extern Object_140114C80* g_0000000141DEAB78;   // 0x0000000141DEAB78
extern int g_0000000141DEAB50;   // 0x0000000141DEAB50
extern unsigned short g_0000000141DEAB58;   // 0x0000000141DEAB58
extern Object_140114C80* g_0000000141DEAAD8;   // 0x0000000141DEAAD8
extern int g_0000000141DEAB2C;   // 0x0000000141DEAB2C
extern int g_0000000141DEAB70;   // 0x0000000141DEAB70

// What the scroll speech panel shows: a text's id.
struct Speech_140115FF0
{
    unsigned short nStringId;               // 0x00
    void* pText;                            // 0x08
    bool bMenu;                             // 0x10
};
extern Speech_140115FF0 g_0000000141C7D160;   // 0x0000000141C7D160
struct IdObjectMap_1400DD120;
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
void sub_00000001401184F0(IdObjectMap_1400DD120& tMap, void* tUnread, const void* pSource);   // 0x00000001401184F0
// iblis: differs the callee never reads its second argument and link-time code generation dropped it at both calls; 0 stands for it

// The selection of a player slot.
// non-original: a range test that always holds and leaves no code; without it the slot's address is worked out once for both uses.
static __forceinline sub_000000014002F440_Element* GetSelection(unsigned int nSlot) { return nSlot < 0x100000000ull ? &g_0000000141D22FE0[nSlot] : nullptr; }
// Resets the input state of a player slot.
static __forceinline void ResetMouseState(unsigned int nSlot)
{
    g_00000001418E5488 = 0x10;
    g_0000000141DEAB70 = 0;
    g_00000001418E518C = 0x10;
    g_0000000141DD2378 = 0;
    g_0000000141DD2370 = 0;
    g_0000000141DCF2EE = 0;
    g_0000000141DCF2EF = 0;
    g_0000000141D22FE0[nSlot].bHeld = false;
    sub_00000001400E98D0(nSlot);
}

static __forceinline void ClearSelection(unsigned int nSlot)
{
    GetSelection(nSlot)->bHeld = false;
    sub_00000001400E98D0(nSlot);
}

static __forceinline void Show(Speech_140115FF0* pSpeech) { sub_00000001401184F0(*static_cast<IdObjectMap_1400DD120*>(g_0000000141E076B0), nullptr, &pSpeech); }
#pragma pack(push, 1)
// Tells the server which unit is no longer talked to.
struct Packet30_140115DC0
{
    unsigned char nKind;                    // 0x00
    int nUnitId;                            // 0x01
};
#pragma pack(pop)

// Opens the panel that shows what a unit says, and ends the talk with the unit before it.
// 0x0000000140115DC0
void sub_0000000140115DC0(Unit_140067700* pUnit, unsigned short nStringId, void* pText)
{
    const int nPlayer = g_PlayerIndex;
    ResetMouseState(nPlayer);
    if (!pUnit)
    {
        if (g_0000000141DEAB30)
        {
            if (g_0000000141DEAB78)
            {
                sub_0000000140114C80(g_0000000141DEAB78);
                g_0000000141DEAB78 = nullptr;
            }
            g_0000000141DEAB30 = 0;
        }
        reinterpret_cast<unsigned int&>(g_0000000141DEAB50) = 0;   // non-original: as another type, which keeps these stores apart from the ones below
        reinterpret_cast<unsigned int&>(g_0000000141DEAB48) = 0;
    }
    else
    {
        if (g_0000000141DEAB50)
        {
            Unit_140067700* const pBefore = sub_0000000140067470(g_0000000141DCF710.apFirst, g_0000000141DEAB48 & 0x7F, g_0000000141DEAB48, 1);
            if (pBefore && pBefore != pUnit)
            {
                Packet30_140115DC0 tPacket;
                tPacket.nKind = 0x30;
                tPacket.nUnitId = g_0000000141DEAB48;
                sub_0000000140120D50(&tPacket, sizeof(tPacket));
                sub_0000000140149800();
            }
        }
        g_0000000141DEAB50 = 1;
        g_0000000141DEAB48 = pUnit->nUnitId;
    }
    ClearSelection(nPlayer);
    g_0000000141DEAB58 = nStringId;
    if (g_0000000141DEAAD8)
        return;

    sub_00000001400F0A80();
    g_0000000141C7D160.nStringId = nStringId;
    g_0000000141C7D160.pText = pText;
    g_0000000141C7D160.bMenu = g_0000000141DEAB28 != 0;
    Show(&g_0000000141C7D160);

    const unsigned long long nAction = HashName("OpenPanel");
    const unsigned long long nTarget = HashName("PanelManager");
    Event_140C79500 tEvent;
    tEvent.pData = nullptr;
    tEvent.bOwned = true;
    tEvent.nManager = nTarget;
    tEvent.nEvent = nAction;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), "ScrollSpeechPanel", 18);
    tEvent.bOwned = true;
    if (g_0000000141E076A8)
        reinterpret_cast<Manager_140115FF0*>(g_0000000141E076A8)->Send(&tEvent);
    if (tEvent.pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141998D18)->Free(tEvent.pData);
    g_0000000141DEAB2C = 1;
}
