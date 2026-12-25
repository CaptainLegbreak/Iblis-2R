struct Handler_1406016E0;
struct Object_140C4D2B0;
struct Widget
{
    char pad000[0x51];
    bool visible;                             // 0x051
    char pad052[0x440 - 0x52];
    Handler_1406016E0* pTarget0x440;            // 0x440
};
struct UI
{
    char unk0x00[0xD0];
    void* group;                            // 0x0D0
    bool bD8;                             // 0x0D8
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern int g_0000000141DEBB30;   // 0x0000000141DEBB30
extern bool g_0000000141DEBB2D;   // 0x0000000141DEBB2D
void sub_0000000140133DD0(void* p);   // 0x0000000140133DD0
void sub_00000001405ED370(void*, bool);   // 0x00000001405ED370
Widget* sub_0000000140156960();   // 0x0000000140156960
void sub_00000001406016E0(Handler_1406016E0* pThis, int nValue);   // 0x00000001406016E0
void sub_0000000140130EC0(unsigned int nValue, bool bFlag);   // 0x0000000140130EC0
struct Panel_140C72830;
void sub_0000000140C73670(Panel_140C72830* pPanel);   // 0x0000000140C73670
Widget* sub_0000000140C2E410();   // 0x0000000140C2E410
void sub_0000000140C57330(Widget* pWidget, bool bClose);   // 0x0000000140C57330
// iblis: differs the call here passes a flag (mov dl, 1)
void sub_00000001405FECC0(Object_140C4D2B0* pObject);   // 0x00000001405FECC0
extern void* g_0000000141C33BD8;   // 0x0000000141C33BD8
extern unsigned long long g_0000000141C33BE0;   // 0x0000000141C33BE0
Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140
struct Owner_140C8F5B0;
void sub_0000000140C8F130(Owner_140C8F5B0* pPanel);   // 0x0000000140C8F130

inline bool IsFree_140C73540()
{
    return g_0000000141E076A8 && !g_0000000141E076A8->bD8;
}
inline void Close_140C73540(Widget* pWidget)
{
    if (pWidget->visible)
        sub_00000001405FECC0(reinterpret_cast<Object_140C4D2B0*>(pWidget));
}

// Closes the panel: gives the cursor back, closes the panels it opened and forgets the name of the last one.
// 0x0000000140C73540
void sub_0000000140C73540(Owner_140C8F5B0* pPanel)
{
    if (g_0000000141DCF25F)
    {
        if (IsFree_140C73540())
        {
            g_0000000141DEBB2D = true;
            sub_0000000140133DD0(*reinterpret_cast<void**>(&g_0000000141DEBB30));
            sub_00000001405ED370(g_0000000141E076A8->group, true);
        }
        Widget* pScreen = sub_0000000140156960();
        if (pScreen)
        {
            Handler_1406016E0* pTarget0x440 = pScreen->pTarget0x440;
            if (pTarget0x440)
            {
                sub_00000001406016E0(pTarget0x440, 1);
                sub_00000001406016E0(pTarget0x440, 2);
            }
        }
    }
    if (IsFree_140C73540())
        sub_0000000140130EC0(1, true);
    sub_0000000140C73670(reinterpret_cast<Panel_140C72830*>(pPanel));
    Widget* pOther = sub_0000000140C2E410();
    if (pOther)
    {
        sub_0000000140C57330(pOther, true);
        Close_140C73540(pOther);
    }
    if (g_0000000141DCF25F && g_0000000141E076A8)
    {
        Widget* pLast = sub_0000000140620140(g_0000000141E076A8, static_cast<const char*>(g_0000000141C33BD8));
        if (pLast)
            Close_140C73540(pLast);
    }
    *static_cast<char*>(g_0000000141C33BD8) = 0;
    g_0000000141C33BE0 = 0;
    sub_0000000140C8F130(pPanel);
}
