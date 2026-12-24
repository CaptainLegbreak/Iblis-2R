// 0x000000014047CF20  select entry nIndex of the current item list: remember it as that list's selection and as
// the current item, show its name, and refresh the current item's widget
struct Selection_14047D860
{
    unsigned long long nIndex;      // 0x00
    bool bValid;                    // 0x08
};

struct ItemRef_14047D860
{
    int nMode;                      // 0x00
    unsigned long long nIndex;      // 0x08
};

struct Entry_14047CF20
{
    char _unk0x00[0x8];
    void* pWidget;      // 0x08
    char szName[1];     // 0x10
};

struct OptionalString_14007E540;
struct Owner_14047E070
{
    OptionalString_14007E540* SetText(const char* szText);   // 0x000000014047E070
};
void sub_0000000140479FC0(void* pWidget, bool bValue);   // 0x0000000140479FC0

extern int g_0000000141C814A4;                       // 0x0000000141C814A4
extern Entry_14047CF20** g_0000000141D26558;         // 0x0000000141D26558
// iblis: differs the list's storage is read here as an array of entry pointers
extern Entry_14047CF20** g_0000000141D26598;         // 0x0000000141D26598
// iblis: differs the list's storage is read here as an array of entry pointers
extern unsigned long long g_0000000141D26560;        // 0x0000000141D26560
extern unsigned long long g_0000000141D265A0;        // 0x0000000141D265A0
extern Selection_14047D860 g_0000000141D26548;       // 0x0000000141D26548
extern Selection_14047D860 g_0000000141D26570;       // 0x0000000141D26570
extern ItemRef_14047D860 g_0000000141D26580;         // 0x0000000141D26580
extern bool g_0000000141D26590;                      // 0x0000000141D26590
extern Owner_14047E070* g_pOwner_14047CF20;

inline unsigned long long Count_14047CF20(int nMode)
{
    return nMode ? g_0000000141D265A0 : g_0000000141D26560;
}

inline Entry_14047CF20* Get_14047CF20(int nMode, unsigned long long nIndex)
{
    if (Count_14047CF20(nMode) > nIndex)
        return (nMode ? g_0000000141D26598 : g_0000000141D26558)[nIndex];
    return 0;
}

// 0x000000014047CF20
void sub_000000014047CF20(int nIndex)
{
    if (nIndex < 0)
        return;
    int nMode = g_0000000141C814A4 != 1;
    unsigned long long nAt = nIndex;
    if (nAt >= Count_14047CF20(nMode))
        return;
    Selection_14047D860& tSelection = nMode == 1 ? g_0000000141D26570 : g_0000000141D26548;
    tSelection.nIndex = nAt;
    if (!tSelection.bValid)
        tSelection.bValid = true;
    ItemRef_14047D860 tRef = { nMode, nAt };
    g_0000000141D26580 = tRef;
    if (!g_0000000141D26590)
        g_0000000141D26590 = true;
    Entry_14047CF20* pEntry = Get_14047CF20(nMode, nAt);
    g_pOwner_14047CF20->SetText(pEntry->szName);
    Entry_14047CF20* pCurrent = Get_14047CF20(g_0000000141D26580.nMode, g_0000000141D26580.nIndex);
    if (pCurrent)
        sub_0000000140479FC0(pCurrent->pWidget, !nMode);
}
