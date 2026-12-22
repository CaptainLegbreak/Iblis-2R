// 0x00000001404C9350  select entry nIndex of the current item list: remember it as that list's selection and as
// the current item, show its name, and refresh the current item's widget
struct Selection_1404C9C90
{
    unsigned long long nIndex;      // 0x00
    bool bValid;                    // 0x08
};

struct ItemRef_1404C9C90
{
    int nMode;                      // 0x00
    unsigned long long nIndex;      // 0x08
};

struct Entry_1404C9350
{
    char _unk0x00[0x8];
    void* pWidget;      // 0x08
    char szName[1];     // 0x10
};

struct OptionalString_14008DFC0;
struct Owner_1404CA4A0
{
    OptionalString_14008DFC0* SetText(const char* szText);   // 0x00000001404CA4A0
};
void sub_00000001404C5F40(void* pWidget, bool bValue);   // 0x00000001404C5F40

extern int g_0000000141D706B0;                       // 0x0000000141D706B0
extern Entry_1404C9350** g_0000000141E157D8;         // 0x0000000141E157D8
// iblis: differs the list's storage is read here as an array of entry pointers
extern Entry_1404C9350** g_0000000141E15818;         // 0x0000000141E15818
// iblis: differs the list's storage is read here as an array of entry pointers
extern unsigned long long g_0000000141E157E0;        // 0x0000000141E157E0
extern unsigned long long g_0000000141E15820;        // 0x0000000141E15820
extern Selection_1404C9C90 g_0000000141E157C8;       // 0x0000000141E157C8
extern Selection_1404C9C90 g_0000000141E157F0;       // 0x0000000141E157F0
extern ItemRef_1404C9C90 g_0000000141E15800;         // 0x0000000141E15800
extern bool g_0000000141E15810;                      // 0x0000000141E15810
extern Owner_1404CA4A0* g_pOwner_1404C9350;

inline unsigned long long Count_1404C9350(int nMode)
{
    return nMode ? g_0000000141E15820 : g_0000000141E157E0;
}

inline Entry_1404C9350* Get_1404C9350(int nMode, unsigned long long nIndex)
{
    if (Count_1404C9350(nMode) > nIndex)
        return (nMode ? g_0000000141E15818 : g_0000000141E157D8)[nIndex];
    return 0;
}

// 0x00000001404C9350
void sub_00000001404C9350(int nIndex)
{
    if (nIndex < 0)
        return;
    int nMode = g_0000000141D706B0 != 1;
    unsigned long long nAt = nIndex;
    if (nAt >= Count_1404C9350(nMode))
        return;
    Selection_1404C9C90& tSelection = nMode == 1 ? g_0000000141E157F0 : g_0000000141E157C8;
    tSelection.nIndex = nAt;
    if (!tSelection.bValid)
        tSelection.bValid = true;
    ItemRef_1404C9C90 tRef = { nMode, nAt };
    g_0000000141E15800 = tRef;
    if (!g_0000000141E15810)
        g_0000000141E15810 = true;
    Entry_1404C9350* pEntry = Get_1404C9350(nMode, nAt);
    g_pOwner_1404C9350->SetText(pEntry->szName);
    Entry_1404C9350* pCurrent = Get_1404C9350(g_0000000141E15800.nMode, g_0000000141E15800.nIndex);
    if (pCurrent)
        sub_00000001404C5F40(pCurrent->pWidget, !nMode);
}
