// iblis: tls:exe
// The options screen closes: lets the input go, saves the settings, puts back an item that was on the cursor, closes the
// visible children and applies the frame limit that was put off.
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
struct Slot_00000001415222E0
{
    char aData[0x1C8];
};
void sub_0000000140135760();   // 0x0000000140135760
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415222E0();   // 0x00000001415222E0
extern Slot_00000001415222E0 g_0000000141E9ACD0[];   // 0x0000000141E9ACD0
struct Initializer_1401559A0
{
    Initializer_1401559A0()
    {
        sub_0000000140135760();
        atexit(sub_00000001415222E0);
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
struct Unit_140236970;
void* sub_0000000140236970(Unit_140236970* pUnit);   // 0x0000000140236970
extern unsigned char g_0000000141DEBB2D;   // 0x0000000141DEBB2D
extern bool g_0000000141DEBB2C;   // 0x0000000141DEBB2C
void sub_0000000140155DA0(Widget* root);   // 0x0000000140155DA0
void sub_0000000140156130(Widget* root, int value);   // 0x0000000140156130
extern int g_0000000141DD238C;   // 0x0000000141DD238C
extern int g_PlayerIndex;   // 0x0000000141DD2314
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
struct Request_14013D160
{
    int n00;
    bool bPending;
};
bool sub_000000014013D160(unsigned char nPage, Unit* pItem, Request_14013D160* pRequest);   // 0x000000014013D160
// std::optional<Position_1401B23C0>: a place of two ints and the flag behind it.
struct Place_1401559A0
{
    void* p00;
    bool bSet;
};
bool sub_000000014013D2A0(Unit* pItem, Unit* pTarget, unsigned char nAction, unsigned char nPage, bool bFlag, const Place_1401559A0* pPlace);   // 0x000000014013D2A0
// iblis: differs the callers of it recorded so far drop its result, and hand it the optional as std::optional
void sub_00000001401396C0(Unit* pItem, bool b);   // 0x00000001401396C0
extern int g_0000000141DEBBA8;   // 0x0000000141DEBBA8
inline int CLIENT_GetInputMode() { return g_0000000141DEBBA8; }
void sub_00000001400915E0();   // 0x00000001400915E0
bool sub_00000001400A62C0(bool bFlag);   // 0x00000001400A62C0
extern int g_00000001418E5E78;   // 0x00000001418E5E78
void* sub_000000014075D5E0(const char* szName);   // 0x000000014075D5E0
struct CVar_14075DB60;
void sub_000000014075DB60(CVar_14075DB60* pSetting, int nValue);   // 0x000000014075DB60

inline Unit* GetCursorItem(Unit* pPlayer)
{
    Inventory* pInventory = static_cast<Inventory*>(sub_0000000140236970(reinterpret_cast<Unit_140236970*>(pPlayer)));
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
    Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
    Unit* pItem = GetCursorItem(pPlayer);
    if (!pItem)
        return;
    Request_14013D160 tRequest;
    tRequest.bPending = false;
    if (sub_000000014013D160(0, pItem, &tRequest))
    {
        Place_1401559A0 tPlace;
        tPlace.bSet = false;
        if (sub_000000014013D2A0(pItem, pPlayer, 0, GetPage(pItem), false, &tPlace))
            return;
    }
    pPlayer = sub_000000014006B290(g_PlayerIndex);
    sub_00000001401396C0(pPlayer ? GetCursorItem(pPlayer) : nullptr, false);
}

// 0x00000001401559A0
void sub_00000001401559A0(Widget* pPanel)
{
    static Initializer_1401559A0 s_tInit;
    --*(int*)g_0000000141E9ACD0;
    g_0000000141DEBB2D = 0;
    g_0000000141DEBB2C = false;
    sub_0000000140155DA0(pPanel);
    sub_0000000140156130(pPanel, pPanel->nValue434);
    if (!g_0000000141DD238C)
        DropCursorItem();
    if (CLIENT_GetInputMode() == 5)
        sub_00000001400915E0();
    for (Widget* pChild : *pPanel)
        if (pChild->active)
            pChild->OnDeactivate();
    // the argument is never read and the link removed it, so its value here is not known
    if (sub_00000001400A62C0(false) && g_00000001418E5E78 != 0x7FFFFFFF)
    {
        void* pSetting = sub_000000014075D5E0("r_frame_limit");
        if (pSetting)
            sub_000000014075DB60(static_cast<CVar_14075DB60*>(pSetting), g_00000001418E5E78);
        g_00000001418E5E78 = 0x7FFFFFFF;
    }
}
