// iblis: tls:exe
// The options screen closes: lets the input go, saves the settings, puts back an item that was on the cursor, closes the
// visible children and applies the frame limit that was put off.
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
struct Slot_00000001415B0A60
{
    char aData[0x1C8];
};
void sub_00000001401619A0();   // 0x00000001401619A0
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415B0A60();   // 0x00000001415B0A60
extern Slot_00000001415B0A60 g_0000000141F8A0E0[];   // 0x0000000141F8A0E0
struct Initializer_14018A100
{
    Initializer_14018A100()
    {
        sub_00000001401619A0();
        atexit(sub_00000001415B0A60);
    }
};
struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void OnActivate();              // slot 6
    virtual void OnDeactivate();            // slot 7

    char pad8[0x50 - 8];
    bool active;                            // 0x50
    Widget** ppChildren;                    // 0x58
    unsigned long long nChildren;           // 0x60
    char pad68[0x434 - 0x68];
    int nValue434;                          // 0x434

    Widget** begin() { return ppChildren; }
    Widget** end() { return ppChildren + nChildren; }
};
struct ItemData
{
    char pad00[0x55];
    unsigned char page;                     // 0x55
};
struct Unit
{
    int nType;                              // 0x00
    char pad04[0xC];
    ItemData* pItemData;                    // 0x10
};
struct Inventory
{
    int signature;                             // 0x00
    char pad04[0x40 - 4];
    Unit* cursor;                      // 0x40
};
struct Unit_14027D6D0;
void* sub_000000014027D6D0(Unit_14027D6D0* pUnit);   // 0x000000014027D6D0
extern unsigned char g_0000000141EDADCD;   // 0x0000000141EDADCD
extern bool g_0000000141EDADCC;   // 0x0000000141EDADCC
void sub_000000014018A500(Widget* root);   // 0x000000014018A500
void sub_000000014018A890(Widget* root, int value);   // 0x000000014018A890
extern int g_0000000141EC1664;   // 0x0000000141EC1664
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
struct Request_14016B530
{
    int n00;
    bool bPending;
};
bool sub_000000014016B530(unsigned char nPage, Unit* pItem, Request_14016B530* pRequest);   // 0x000000014016B530
// std::optional<Position_1401F4BA0>: a place of two ints and the flag behind it.
struct Place_14018A100
{
    void* p00;
    bool bSet;
};
bool sub_000000014016B660(Unit* pItem, Unit* pTarget, unsigned char nAction, unsigned char nPage, bool bFlag, const Place_14018A100* pPlace);   // 0x000000014016B660
// iblis: differs the callers of it recorded so far drop its result, and hand it the optional as std::optional
void sub_0000000140167BE0(Unit* pItem, bool b);   // 0x0000000140167BE0
int sub_000000014015FE80();   // 0x000000014015FE80
void sub_00000001400A1E60();   // 0x00000001400A1E60
bool sub_00000001400BD230(bool bFlag);   // 0x00000001400BD230
extern int g_00000001419D4E5C;   // 0x00000001419D4E5C
void* sub_00000001407CE520(const char* szName);   // 0x00000001407CE520
struct CVar_1407CEAA0;
void sub_00000001407CEAA0(CVar_1407CEAA0* pSetting, int nValue);   // 0x00000001407CEAA0

inline Unit* GetCursorItem(Unit* pPlayer)
{
    Inventory* pInventory = static_cast<Inventory*>(sub_000000014027D6D0(reinterpret_cast<Unit_14027D6D0*>(pPlayer)));
    if (pInventory && pInventory->signature == 0x1020304)
        return pInventory->cursor;
    return nullptr;
}
inline unsigned char GetPage(Unit* pItem)
{
    if (pItem->nType == 4 && pItem->pItemData)
        return pItem->pItemData->page;
    return 0xFF;
}
inline void DropCursorItem()
{
    Unit* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    Unit* pItem = GetCursorItem(pPlayer);
    if (!pItem)
        return;
    Request_14016B530 tRequest;
    tRequest.bPending = false;
    if (sub_000000014016B530(0, pItem, &tRequest))
    {
        Place_14018A100 tPlace;
        tPlace.bSet = false;
        if (sub_000000014016B660(pItem, pPlayer, 0, GetPage(pItem), false, &tPlace))
            return;
    }
    pPlayer = sub_0000000140073B10(g_PlayerIndex);
    sub_0000000140167BE0(pPlayer ? GetCursorItem(pPlayer) : nullptr, false);
}

// 0x000000014018A100
void sub_000000014018A100(Widget* pPanel)
{
    static Initializer_14018A100 s_tInit;
    --*(int*)g_0000000141F8A0E0;
    g_0000000141EDADCD = 0;
    g_0000000141EDADCC = false;
    sub_000000014018A500(pPanel);
    sub_000000014018A890(pPanel, pPanel->nValue434);
    if (!g_0000000141EC1664)
        DropCursorItem();
    if (sub_000000014015FE80() == 5)
        sub_00000001400A1E60();
    for (Widget* pChild : *pPanel)
        if (pChild->active)
            pChild->OnDeactivate();
    if (sub_00000001400BD230(false) && g_00000001419D4E5C != 0x7FFFFFFF)
    {
        void* pSetting = sub_00000001407CE520("r_frame_limit");
        if (pSetting)
            sub_00000001407CEAA0(static_cast<CVar_1407CEAA0*>(pSetting), g_00000001419D4E5C);
        g_00000001419D4E5C = 0x7FFFFFFF;
    }
}
