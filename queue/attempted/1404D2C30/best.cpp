#include <cstring>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00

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
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
    __forceinline void Assign(const char* pText, unsigned long long nLength)
    {
        sub_0000000140069E00(this, pText, nLength);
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
struct String_1404D4AF0;
struct StringView_1404D4AF0;
String_1404D4AF0* sub_00000001404D4AF0(String_1404D4AF0* pString, const StringView_1404D4AF0* pSource);   // 0x00000001404D4AF0

struct TaggedSlot14008DC40;
void sub_000000014008DC40(TaggedSlot14008DC40* pSlot);   // 0x000000014008DC40
struct Slot_1404D4E40;
void sub_00000001404D4E40(Slot_1404D4E40* pLeft, Slot_1404D4E40* pRight);   // 0x00000001404D4E40

struct Panel_1404D2C30;
struct Owner;
void sub_00000001404D3480(Panel_1404D2C30* pThis, Owner* pKey);   // 0x00000001404D3480
extern void* g_0000000141736420[];   // 0x0000000141736420

// What std::bind(&Panel::OnDone, pPanel, _1) keeps: the placeholder has no value.
struct BoundArgs_1404D2C30
{
    char aPlaceholder[8];                   // 0x00
    Panel_1404D2C30* pPanel;                // 0x08

    BoundArgs_1404D2C30(Panel_1404D2C30* p) : pPanel(p) {}
};
struct Callable_1404D2C30
{
    void** pVtbl;                           // 0x00
    void (*pfnMember)(Panel_1404D2C30*, Owner*);   // 0x08
    BoundArgs_1404D2C30 tArgs;              // 0x10
};
struct Callback_1404D2C30
{
    unsigned long long nTagged;             // 0x00
    char aStorage2[0x20];                   // 0x08

    __forceinline Callback_1404D2C30(void (*pfnMember)(Panel_1404D2C30*, Owner*), const BoundArgs_1404D2C30& tArgs)
    {
        Callable_1404D2C30* pCallable = reinterpret_cast<Callable_1404D2C30*>(this);
        pCallable->pfnMember = pfnMember;
        pCallable->pVtbl = g_0000000141736420;
        pCallable->tArgs = tArgs;
    }
    Callback_1404D2C30() {}
    __forceinline void Swap(Callback_1404D2C30& tOther)
    {
        sub_00000001404D4E40(reinterpret_cast<Slot_1404D4E40*>(this), reinterpret_cast<Slot_1404D4E40*>(&tOther));
    }
    __forceinline ~Callback_1404D2C30()
    {
        sub_000000014008DC40(reinterpret_cast<TaggedSlot14008DC40*>(this));
    }
};

// What the main menu asks the game service for.
struct Request_1404CD630
{
    char unk0x00[0x18];
    Callback_1404D2C30 tCallback;           // 0x018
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

    Request_1404CD630(unsigned char nGameType);   // 0x00000001404CD630
    ~Request_1404CD630();   // 0x00000001404CD7B0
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
D2CharacterInfo* sub_00000001404C9460();   // 0x00000001404C9460

struct Panel_1404D2C30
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

struct Registry_140C062C0
{
    char unk0x000000[0x516448];
    long long nSeason;                      // 0x516448
    char unk0x516450[0x2F040];
    char tCreateGame[1];                    // 0x545490
};
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0

struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_00000001401D63F0();   // 0x00000001401D63F0
Setting_00000001400A4060* sub_00000001401D6510();   // 0x00000001401D6510
Setting_00000001400A4060* sub_00000001401D6750();   // 0x00000001401D6750
int sub_0000000140823E40(Setting_00000001400A4060* pSetting);   // 0x0000000140823E40
extern char g_0000000141D67959;   // 0x0000000141D67959
extern char g_0000000141D67E2B[];   // 0x0000000141D67E2B

struct Signal_140145E20;
struct Argument_140145E20;
void sub_0000000140C22DD0(Signal_140145E20* pSignal, Argument_140145E20* pArgument);   // 0x0000000140C22DD0

struct Widget
{
    char unk0x00[0x51];
    bool bActive;                           // 0x51
};
struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60
void* sub_00000001404C3C50(const StringView* pName);   // 0x00000001404C3C50
struct Widget_140656180;
void sub_0000000140656180(Widget_140656180* pWidget);   // 0x0000000140656180
void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

inline bool UI_IsPanelOpen(const char* szName)
{
    if (!g_0000000141EF6910)
        return false;
    Widget* pPanel = sub_000000014068FC60(g_0000000141EF6910, szName);
    return pPanel && pPanel->bActive;
}

struct RawName
{
    void* aStorage[sizeof(FixedString<0x80>) / 8];

    RawName() {}
};
inline RawName MakeRaw() { return RawName(); }
inline Callback_1404D2C30 MakeCallback(Panel_1404D2C30* pThis)
{
    return Callback_1404D2C30(sub_00000001404D3480, BoundArgs_1404D2C30(pThis));
}
inline FixedString<0x80>& ConstructName(void* pString, const StringView& tText)
{
    return *reinterpret_cast<FixedString<0x80>*>(sub_00000001404D4AF0(reinterpret_cast<String_1404D4AF0*>(pString), reinterpret_cast<const StringView_1404D4AF0*>(&tText)));
}

// Creates a game for the selected character with the options the player chose, and shows that it is being created.
// 0x00000001404D2C30
void sub_00000001404D2C30(Panel_1404D2C30* pThis, int nTemplate, int nMaxPlayers, int nLevelRange, bool b235, const StringView* pName)
{
    D2CharacterInfo* pCharacter = sub_00000001404C9460();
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
    const long long nCurrentSeason = sub_0000000140C062C0()->nSeason;
    Request_1404CD630 tRequest(nGameType);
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
    tRequest.b231 = g_0000000141D67959;
    tRequest.nClass = nClass;
    tRequest.n233 = n1CC;
    tRequest.b234 = sub_0000000140823E40(sub_00000001401D63F0()) != 0;
    tRequest.b235 = b235;
    tRequest.b236 = sub_0000000140823E40(sub_00000001401D6510()) != 0;
    tRequest.n237 = static_cast<unsigned char>(sub_0000000140823E40(sub_00000001401D6750()));
    tRequest.tRegion.Assign(g_0000000141D67E2B);
    tRequest.n350 = n228;
    {
        RawName&& tRaw = RawName();
        FixedString<0x80>& tText = ConstructName(&tRaw, *pName);
        tRequest.tName = tText;
        tText.~FixedString<0x80>();
    }
    Callback_1404D2C30(sub_00000001404D3480, BoundArgs_1404D2C30(pThis)).Swap(tRequest.tCallback);
    sub_0000000140C22DD0(reinterpret_cast<Signal_140145E20*>(sub_0000000140C062C0()->tCreateGame), reinterpret_cast<Argument_140145E20*>(&tRequest));
    if (!UI_IsPanelOpen("BlockingPanel"))
    {
        const StringView tText = { "CreatingGame", 12 };
        sub_0000000140656180(static_cast<Widget_140656180*>(sub_00000001404C3C50(&tText)));
    }
    }
    else
        sub_0000000140BD1C10("\"MainMenuHDPanel\"", 4, "<>", 0, "CreateGame Failed -- No character was selected.");
}
