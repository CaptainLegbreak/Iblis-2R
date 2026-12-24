#include <cstring>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0

// A string whose first characters are kept in place; the top bit of its capacity marks storage it does not own.
template <unsigned int N>
struct FixedString
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[N];                        // 0x18

    FixedString() {}
    __forceinline ~FixedString()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
    __forceinline void Assign(const char* pText, unsigned long long nLength)
    {
        sub_00000001400648B0(this, pText, nLength);
    }
    __forceinline void Assign(const char* szText)
    {
        Assign(szText, *szText ? strlen(szText) : 0);
    }
    __forceinline FixedString& operator=(const FixedString& tOther)
    {
        if (this != &tOther)
            Assign(tOther.pData, tOther.nSize);
        return *this;
    }
};
struct String_1404883D0;
struct StringView_1404883D0;
String_1404883D0* sub_00000001404883D0(String_1404883D0* pString, const StringView_1404883D0* pSource);   // 0x00000001404883D0

struct TaggedSlot14007E4D0;
void sub_000000014007E4D0(TaggedSlot14007E4D0* pSlot);   // 0x000000014007E4D0
struct Slot_140488720;
void sub_0000000140488720(Slot_140488720* pLeft, Slot_140488720* pRight);   // 0x0000000140488720

struct Panel_140486530;
struct Owner;
void sub_0000000140486D80(Panel_140486530* pThis, Owner* pKey);   // 0x0000000140486D80
extern void* g_0000000141649980[];   // 0x0000000141649980

// What std::bind(&Panel::OnDone, pPanel, _1) keeps: the placeholder has no value.
struct BoundArgs_140486530
{
    char aPlaceholder[8];                   // 0x00
    Panel_140486530* pPanel;                // 0x08

    BoundArgs_140486530(Panel_140486530* p) : pPanel(p) {}
};
struct Callable_140486530
{
    void** pVtbl;                           // 0x00
    void (*pfnMember)(Panel_140486530*, Owner*);   // 0x08
    BoundArgs_140486530 tArgs;              // 0x10
};
struct Callback_140486530
{
    unsigned long long nTagged;             // 0x00
    char aStorage2[0x20];                   // 0x08

    __forceinline Callback_140486530(void (*pfnMember)(Panel_140486530*, Owner*), const BoundArgs_140486530& tArgs)
    {
        Callable_140486530* pCallable = reinterpret_cast<Callable_140486530*>(this);
        pCallable->pfnMember = pfnMember;
        pCallable->pVtbl = g_0000000141649980;
        pCallable->tArgs = tArgs;
    }
    Callback_140486530() {}
    __forceinline void Swap(Callback_140486530& tOther)
    {
        sub_0000000140488720(reinterpret_cast<Slot_140488720*>(this), reinterpret_cast<Slot_140488720*>(&tOther));
    }
    __forceinline ~Callback_140486530()
    {
        sub_000000014007E4D0(reinterpret_cast<TaggedSlot14007E4D0*>(this));
    }
};

// What the main menu asks the game service for.
struct Request_140481280
{
    char unk0x00[0x18];
    Callback_140486530 tCallback;           // 0x018
    FixedString<0x40> tAccount;             // 0x040
    FixedString<0x40> tCharacter;           // 0x098
    FixedString<0x80> tText2;               // 0x0F0
    FixedString<0x80> tName;                // 0x188
    int nTemplate;                          // 0x220
    int nFlags;                             // 0x224
    int nMaxPlayers;                        // 0x228
    int nLevelRange;                        // 0x22C
    bool bHasLevelRange;                    // 0x230
    char b231;                              // 0x231
    unsigned char nClass;                   // 0x232
    unsigned char n233;                     // 0x233
    bool b234;                              // 0x234
    bool b235;                              // 0x235
    bool b236;                              // 0x236
    unsigned char n237;                              // 0x237
    FixedString<0x100> tRegion;             // 0x238
    int n350;                               // 0x350
    bool bGameType;                       // 0x354

    Request_140481280(unsigned char nGameType);   // 0x0000000140481280
    ~Request_140481280();   // 0x0000000140481400
};

struct D2CharacterInfo
{
    char unk0x000[0x120];
    unsigned char nClass;                   // 0x120
    char unk0x121;
    unsigned short wSaveFlags;              // 0x122
    unsigned char nGameType;                // 0x124
    char unk0x125[3];
    unsigned char nSeason;                  // 0x128
};
D2CharacterInfo* sub_000000014047D030();   // 0x000000014047D030

struct Panel_140486530
{
    char unk0x000[0x1CC];
    unsigned char n1CC;                     // 0x1CC
    char unk0x1CD[3];
    StringView tAccount;                    // 0x1D0
    char unk0x1E0[0x48];
    int n228;                               // 0x228
    char unk0x22C[4];
    StringView tCharacter;                  // 0x230
};

struct Registry_140B8B7B0
{
    char unk0x000000[0x516448];
    long long nSeason;                      // 0x516448
    char unk0x516450[0x2F040];
    char tCreateGame[1];                    // 0x545490
};
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0

struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140193F90();   // 0x0000000140193F90
Setting_0000000140093760* sub_00000001401940B0();   // 0x00000001401940B0
Setting_0000000140093760* sub_00000001401942F0();   // 0x00000001401942F0
int sub_00000001407B2D20(Setting_0000000140093760* pSetting);   // 0x00000001407B2D20
extern char g_0000000141C78748;   // 0x0000000141C78748
extern char g_0000000141C78C1A[];   // 0x0000000141C78C1A

struct Signal_140120330;
struct Argument_140120330;
void sub_0000000140BA8100(Signal_140120330* pSignal, Argument_140120330* pArgument);   // 0x0000000140BA8100

struct Widget
{
    char unk0x00[0x51];
    bool bActive;                           // 0x51
};
struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140
void* sub_0000000140477D70(const StringView* pName);   // 0x0000000140477D70
struct Widget_1405E6850;
void sub_00000001405E6850(Widget_1405E6850* pWidget);   // 0x00000001405E6850
void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

inline bool UI_IsPanelOpen(const char* szName)
{
    if (!g_0000000141E076A8)
        return false;
    Widget* pPanel = sub_0000000140620140(g_0000000141E076A8, szName);
    return pPanel && pPanel->bActive;
}

struct RawName
{
    void* aStorage[sizeof(FixedString<0x80>) / 8];

    RawName() {}
};
inline RawName MakeRaw() { return RawName(); }
inline Callback_140486530 MakeCallback(Panel_140486530* pThis)
{
    return Callback_140486530(sub_0000000140486D80, BoundArgs_140486530(pThis));
}
inline FixedString<0x80>& ConstructName(void* pString, const StringView& tText)
{
    return *reinterpret_cast<FixedString<0x80>*>(sub_00000001404883D0(reinterpret_cast<String_1404883D0*>(pString), reinterpret_cast<const StringView_1404883D0*>(&tText)));
}

// Creates a game for the selected character with the options the player chose, and shows that it is being created.
// 0x0000000140486530
void sub_0000000140486530(Panel_140486530* pThis, int nTemplate, int nMaxPlayers, int nLevelRange, bool b235, const StringView* pName)
{
    D2CharacterInfo* pCharacter = sub_000000014047D030();
    if (pCharacter)
    {
    const int n228 = pThis->n228;
    const unsigned long long nAccount = pThis->tAccount.nSize;
    const unsigned char nGameType = pCharacter->nGameType;
    const char* pAccount = pThis->tAccount.pData;
    const unsigned char n1CC = pThis->n1CC;
    const char* pCharacterName = pThis->tCharacter.pData;
    const unsigned short nSaveFlags = pCharacter->wSaveFlags;
    const unsigned char nClass = pCharacter->nClass;
    const unsigned char nSeason = pCharacter->nSeason;
    const unsigned long long nCharacterName = pThis->tCharacter.nSize;
    const long long nCurrentSeason = sub_0000000140B8B7B0()->nSeason;
    Request_140481280 tRequest(nGameType);
    tRequest.tAccount.Assign(pAccount, nAccount);
    tRequest.tCharacter.Assign(pCharacterName, nCharacterName);
    tRequest.nTemplate = nTemplate;
    unsigned int nFlags = nSaveFlags;
    if ((nFlags & 0x40) && nSeason != (nCurrentSeason != -1 ? nCurrentSeason : 0))
        nFlags &= ~0x40;
    tRequest.nFlags = nFlags;
    tRequest.nMaxPlayers = nMaxPlayers;
    tRequest.nLevelRange = nLevelRange;
    tRequest.bHasLevelRange = nLevelRange < 99;
    tRequest.b231 = g_0000000141C78748;
    tRequest.nClass = nClass;
    tRequest.n233 = n1CC;
    tRequest.b234 = sub_00000001407B2D20(sub_0000000140193F90()) != 0;
    tRequest.b235 = b235;
    tRequest.b236 = sub_00000001407B2D20(sub_00000001401940B0()) != 0;
    tRequest.n237 = static_cast<unsigned char>(sub_00000001407B2D20(sub_00000001401942F0()));
    tRequest.tRegion.Assign(g_0000000141C78C1A);
    tRequest.n350 = n228;
    {
        RawName&& tRaw = RawName();
        FixedString<0x80>& tText = ConstructName(&tRaw, *pName);
        tRequest.tName = tText;
        tText.~FixedString<0x80>();
    }
    Callback_140486530(sub_0000000140486D80, BoundArgs_140486530(pThis)).Swap(tRequest.tCallback);
    sub_0000000140BA8100(reinterpret_cast<Signal_140120330*>(sub_0000000140B8B7B0()->tCreateGame), reinterpret_cast<Argument_140120330*>(&tRequest));
    if (!UI_IsPanelOpen("BlockingPanel"))
    {
        const StringView tText = { "CreatingGame", 12 };
        sub_00000001405E6850(static_cast<Widget_1405E6850*>(sub_0000000140477D70(&tText)));
    }
    }
    else
        sub_0000000140B57020("\"MainMenuHDPanel\"", 4, "<>", 0, "CreateGame Failed -- No character was selected.");
}
