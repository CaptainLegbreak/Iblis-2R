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
struct Event_140115FF0
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    void* pData = nullptr;                  // 0x10
    bool bEnabled = true;                   // 0x18

    Event_140115FF0(unsigned long long nTargetName, unsigned long long nActionName)
    {
        nTarget = nTargetName;
        nAction = nActionName;
    }
    ~Event_140115FF0()
    {
        if (pData)
            reinterpret_cast<IAllocator*>((char*)&g_0000000141998D18)->Free(pData);
    }
};
struct Manager_140115FF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140115FF0* pEvent);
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

// One line of a popup's text.
struct Line_140114580;
// The popup with the text: its lines and size.
struct Object_140114C80
{
    Line_140114580* pFirst;                 // 0x00
    int nLines;                             // 0x08
    unsigned short nWidth;                  // 0x0C
    unsigned short nHeight;                 // 0x0E
    int nState;                             // 0x10
};
struct Popup_1401147D0;
int sub_000000014065F0E0(int nFont);   // 0x000000014065F0E0
// iblis: differs it returns the font it replaces, which the callers here put back (Iblis-Codex D2Win_10127_SetFont)
void* sub_0000000140477C70(unsigned short wKey, void* pDefault);   // 0x0000000140477C70
Line_140114580* sub_0000000140114580(const char* pText, int* pCount);   // 0x0000000140114580
void sub_00000001401147D0(Popup_1401147D0* pPopup);   // 0x00000001401147D0
extern void* g_00000001419018F8;   // 0x00000001419018F8

extern int g_0000000141DEAB50;   // 0x0000000141DEAB50
extern unsigned short g_0000000141ED9DE8;   // 0x0000000141ED9DE8
extern Object_140114C80* g_0000000141DEAAD8;   // 0x0000000141DEAAD8
extern int g_0000000141DEAB2C;   // 0x0000000141DEAB2C
extern int g_0000000141DEAB70;   // 0x0000000141DEAB70

// What the scroll speech panel shows: a text's id.
struct Speech_140115FF0
{
    unsigned short nStringId;               // 0x00
    void* pText;                            // 0x08
};
extern Speech_140115FF0 g_0000000141C7D160;   // 0x0000000141C7D160
struct IdObjectMap_1400DD120;
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
void sub_00000001401184F0(IdObjectMap_1400DD120& tMap, void* tUnread, const void* pSource);   // 0x00000001401184F0
// iblis: differs the callee never reads its second argument and link-time code generation dropped it at both calls; 0 stands for it

// The selection of a player slot.
static __forceinline sub_000000014002F440_Element* GetSelection(unsigned int nSlot)
{
    // non-original: a range test that always holds and leaves no code; without it the slot's index is worked out once for both uses.
    return nSlot < 0x100000000ull ? &g_0000000141D22FE0[nSlot] : nullptr;
}

// Resets the input state of a player slot.
static __forceinline void ResetMouseState(unsigned int nSlot)
{
    g_00000001418E5488 = 0x10;
    g_00000001418E518C = 0x10;
    g_0000000141DD2378 = 0;
    g_0000000141DD2370 = 0;
    g_0000000141DCF2EE = 0;
    g_0000000141DCF2EF = 0;
    GetSelection(nSlot)->bHeld = false;
    sub_00000001400E98D0(nSlot);
}

static __forceinline void ClearSelection(unsigned int nSlot)
{
    g_0000000141D22FE0[nSlot].bHeld = false;
    sub_00000001400E98D0(nSlot);
}

static __forceinline Object_140114C80* CreatePopup(const char* szText)
{
    Object_140114C80* pPopup = static_cast<Object_140114C80*>(reinterpret_cast<IAllocator*>(sub_0000000140B3AC60())->Alloc(sizeof(Object_140114C80), 16));
    const int nOldFont = sub_000000014065F0E0(8);
    pPopup->pFirst = sub_0000000140114580(szText, &pPopup->nLines);
    pPopup->nWidth = 0x145;
    pPopup->nHeight = 0x70;
    sub_000000014065F0E0(nOldFont);
    sub_00000001401147D0(reinterpret_cast<Popup_1401147D0*>(pPopup));
    return pPopup;
}

// Opens the panel that shows a spoken text (Iblis-Codex WARDENCLIENT_OpenTextPanel).
// 0x0000000140115FF0
void WARDENCLIENT_OpenTextPanel(unsigned short nStringId)
{
    const int nPlayer = g_PlayerIndex;
    ResetMouseState(nPlayer);
    g_0000000141DEAB50 = 0;
    ClearSelection(nPlayer);
    g_0000000141ED9DE8 = nStringId;
    if (g_0000000141DEAAD8)
        return;

    const int nOldFont = sub_000000014065F0E0(8);
    g_0000000141DEAAD8 = CreatePopup(static_cast<const char*>(sub_0000000140477C70(nStringId, g_00000001419018F8)));
    sub_000000014065F0E0(nOldFont);
    g_0000000141DEAAD8->nState = 0;
    g_0000000141DEAB2C = 1;
    if (nStringId == 0x7F || nStringId == 0x4E22 || nStringId == 0x4EC9 || nStringId == 0x4EA3 || nStringId == 0x18C)
        g_0000000141DEAB70 = 1;

    g_0000000141C7D160.nStringId = nStringId;
    g_0000000141C7D160.pText = nullptr;
    Speech_140115FF0* pSpeech = &g_0000000141C7D160;
    sub_00000001401184F0(*static_cast<IdObjectMap_1400DD120*>(g_0000000141E076B0), nullptr, &pSpeech);

    const unsigned long long nAction = HashName("OpenPanel");
    const unsigned long long nTarget = HashName("PanelManager");
    Event_140115FF0 tEvent(nTarget, nAction);
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), "ScrollSpeechPanel", 18);
    tEvent.bEnabled = true;
    if (g_0000000141E076A8)
        reinterpret_cast<Manager_140115FF0*>(g_0000000141E076A8)->Send(&tEvent);
}
