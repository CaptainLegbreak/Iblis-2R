// iblis: std:c++17
#include <new>

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0

// The rest of a name's FNV-1a hash, whose first character the compiler folds into the seed.
static __forceinline unsigned long long HashName(const char* szName)
{
    return sub_00000001400649B0(szName + 1, (0xcbf29ce484222325ull ^ (unsigned char)*szName) * 0x100000001b3ull);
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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
struct Event_140138630
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    void* pData = nullptr;                  // 0x10
    bool bEnabled = true;                   // 0x18

    Event_140138630(unsigned long long nTargetName, unsigned long long nActionName)
    {
        nTarget = nTargetName;
        nAction = nActionName;
    }
    ~Event_140138630()
    {
        if (pData)
            reinterpret_cast<IAllocator*>((char*)&g_0000000141A87F18)->Free(pData);
    }
};
struct Manager_140138630
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140138630* pEvent);
};
struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern int g_00000001419D4468;   // 0x00000001419D4468
extern int g_00000001419D416C;   // 0x00000001419D416C
extern int g_0000000141EC1650;   // 0x0000000141EC1650
extern int g_0000000141EC1648;   // 0x0000000141EC1648
extern char g_0000000141EBE5C6;   // 0x0000000141EBE5C6
extern char g_0000000141EBE5C7;   // 0x0000000141EBE5C7
struct sub_000000014002F5E0_Element
{
    bool bEnabled;                          // 0x00
    bool bHeld;                             // 0x01
    char _unk0x02[0x0E];
};
extern sub_000000014002F5E0_Element g_0000000141E12220[];   // 0x0000000141E12220
void sub_00000001401073B0(unsigned int nSlot);   // 0x00000001401073B0

// One line of a popup's text.
struct Line_1401368B0;
// The popup with the text: its lines and size.
struct Object_140136FB0
{
    Line_1401368B0* pFirst;                 // 0x00
    int nLines;                             // 0x08
    unsigned short nWidth;                  // 0x0C
    unsigned short nHeight;                 // 0x0E
    int nState;                             // 0x10
};
struct Popup_140136B00;
int sub_00000001406CEC80(int nFont);   // 0x00000001406CEC80
// iblis: differs it returns the font it replaces, which the callers here put back (Iblis-Codex D2Win_10127_SetFont)
void* sub_00000001404C3B50(unsigned short wKey, void* pDefault);   // 0x00000001404C3B50
Line_1401368B0* sub_00000001401368B0(const char* pText, int* pCount);   // 0x00000001401368B0
void sub_0000000140136B00(Popup_140136B00* pPopup);   // 0x0000000140136B00
extern void* g_00000001419F0968;   // 0x00000001419F0968

extern int g_0000000141ED9DE0;   // 0x0000000141ED9DE0
extern unsigned short g_0000000141ED9DE8;   // 0x0000000141ED9DE8
extern Object_140136FB0* g_0000000141ED9E20;   // 0x0000000141ED9E20
extern int g_0000000141ED9DBC;   // 0x0000000141ED9DBC
extern int g_0000000141ED9E00;   // 0x0000000141ED9E00

// What the scroll speech panel shows: a text's id.
struct Speech_140138630
{
    unsigned short nStringId;               // 0x00
    void* pText;                            // 0x08
};
extern Speech_140138630 g_0000000141D6C370;   // 0x0000000141D6C370
struct IdObjectMap_1400F9010;
extern void* g_0000000141EF6918;   // 0x0000000141EF6918
void sub_000000014013DAA0(IdObjectMap_1400F9010& tMap, void* tUnread, const void* pSource);   // 0x000000014013DAA0
// iblis: differs the callee never reads its second argument and link-time code generation dropped it at both calls; 0 stands for it

// The selection of a player slot.
static __forceinline sub_000000014002F5E0_Element* GetSelection(unsigned int nSlot)
{
    // non-original: a range test that always holds and leaves no code; without it the slot's index is worked out once for both uses.
    return nSlot < 0x100000000ull ? &g_0000000141E12220[nSlot] : nullptr;
}

// Resets the input state of a player slot.
static __forceinline void ResetMouseState(unsigned int nSlot)
{
    g_00000001419D4468 = 0x10;
    g_00000001419D416C = 0x10;
    g_0000000141EC1650 = 0;
    g_0000000141EC1648 = 0;
    g_0000000141EBE5C6 = 0;
    g_0000000141EBE5C7 = 0;
    GetSelection(nSlot)->bHeld = false;
    sub_00000001401073B0(nSlot);
}

static __forceinline void ClearSelection(unsigned int nSlot)
{
    g_0000000141E12220[nSlot].bHeld = false;
    sub_00000001401073B0(nSlot);
}

static __forceinline Object_140136FB0* CreatePopup(const char* szText)
{
    Object_140136FB0* pPopup = static_cast<Object_140136FB0*>(reinterpret_cast<IAllocator*>(sub_0000000140BB4BD0())->Alloc(sizeof(Object_140136FB0), 16));
    const int nOldFont = sub_00000001406CEC80(8);
    pPopup->pFirst = sub_00000001401368B0(szText, &pPopup->nLines);
    pPopup->nWidth = 0x145;
    pPopup->nHeight = 0x70;
    sub_00000001406CEC80(nOldFont);
    sub_0000000140136B00(reinterpret_cast<Popup_140136B00*>(pPopup));
    return pPopup;
}

// Opens the panel that shows a spoken text (Iblis-Codex WARDENCLIENT_OpenTextPanel).
// 0x0000000140138630
void WARDENCLIENT_OpenTextPanel(unsigned short nStringId)
{
    const int nPlayer = g_PlayerIndex;
    ResetMouseState(nPlayer);
    g_0000000141ED9DE0 = 0;
    ClearSelection(nPlayer);
    g_0000000141ED9DE8 = nStringId;
    if (g_0000000141ED9E20)
        return;

    const int nOldFont = sub_00000001406CEC80(8);
    g_0000000141ED9E20 = CreatePopup(static_cast<const char*>(sub_00000001404C3B50(nStringId, g_00000001419F0968)));
    sub_00000001406CEC80(nOldFont);
    g_0000000141ED9E20->nState = 0;
    g_0000000141ED9DBC = 1;
    if (nStringId == 0x7F || nStringId == 0x4E22 || nStringId == 0x4EC9 || nStringId == 0x4EA3 || nStringId == 0x18C)
        g_0000000141ED9E00 = 1;

    g_0000000141D6C370.nStringId = nStringId;
    g_0000000141D6C370.pText = nullptr;
    Speech_140138630* pSpeech = &g_0000000141D6C370;
    sub_000000014013DAA0(*static_cast<IdObjectMap_1400F9010*>(g_0000000141EF6918), nullptr, &pSpeech);

    const unsigned long long nAction = HashName("OpenPanel");
    const unsigned long long nTarget = HashName("PanelManager");
    Event_140138630 tEvent(nTarget, nAction);
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), "ScrollSpeechPanel", 18);
    tEvent.bEnabled = true;
    if (g_0000000141EF6910)
        reinterpret_cast<Manager_140138630*>(g_0000000141EF6910)->Send(&tEvent);
}
