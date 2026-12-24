struct Widget
{
    char aPad[0x51];
    bool visible;                      // 0x51
};
struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140

void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0

struct Target_0000000140C373F0
{
    char pad000[0x88];
    char tName[0x18];                       // 0x88
};
void sub_0000000140607800(Target_0000000140C373F0* pTarget);   // 0x0000000140607800

// A list of entries the user switches between.
struct List_140155C80
{
    char pad000[0x558];
    int nCount;                             // 0x558
    char pad55C[0xE08 - 0x55C];
    Target_0000000140C373F0* aEntries[1];   // 0xE08
};
void sub_00000001405FAF30(List_140155C80* pList, int nIndex, bool bSelect);   // 0x00000001405FAF30
void sub_00000001405FB0D0(List_140155C80* pList);   // 0x00000001405FB0D0

struct Text_140155C80
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct Options_140155C80
{
    char pad0[4];
    bool bChanged;                          // 0x04
};

// What an insert hands back: where the entry is and whether it is new.
struct Inserted_140155C80
{
    void* pNode;
    bool bInserted;
};

struct Names_140155C80
{
    Inserted_140155C80 sub_00000001401569D0(void* pKey, int* pIndex);   // 0x00000001401569D0
};

struct Changes_140155C80
{
    Inserted_140155C80 sub_0000000140156B70(int* pIndex, Options_140155C80* pOptions);   // 0x0000000140156B70
};

struct Switcher_140155C80
{
    char pad000[0x448];
    List_140155C80* pList;                  // 0x448
    List_140155C80* pSwitcherList;          // 0x450
    Names_140155C80 tNames;                 // 0x458
    char pad459[0x468 - 0x459];
    unsigned long long nIndex;              // 0x468
    char pad470[0x478 - 0x470];
    Changes_140155C80 tChanges;             // 0x478

    void sub_0000000140156260();   // 0x0000000140156260
    void sub_0000000140155C80(void* pKey, const Text_140155C80* pText, Options_140155C80* pOptions);
};

// Renames the selected entry of the visible list, records it, and records the options when they changed; the options
// are marked unchanged afterwards.
// 0x0000000140155C80
void Switcher_140155C80::sub_0000000140155C80(void* pKey, const Text_140155C80* pText, Options_140155C80* pOptions)
{
    List_140155C80* pShown;
    Widget* pWidget;
    if (g_0000000141E076A8 && (pWidget = sub_0000000140620140(g_0000000141E076A8, "UISwitcher")) != nullptr && pWidget->visible)
        pShown = pSwitcherList;
    else
        pShown = pList;
    if (pShown && nIndex <= (unsigned long long)(long long)pShown->nCount)
    {
        int nSelected = (int)nIndex;
        sub_00000001405FAF30(pShown, nSelected, true);
        if (Target_0000000140C373F0* pEntry = pShown->aEntries[nSelected])
        {
            sub_00000001400648B0(pEntry->tName, pText->pData, pText->nSize);
            sub_0000000140607800(pEntry);
            sub_00000001405FB0D0(pShown);
        }
        Inserted_140155C80 tResult = tNames.sub_00000001401569D0(pKey, &nSelected);
        if (pOptions->bChanged)
            tResult = tChanges.sub_0000000140156B70(&nSelected, pOptions);
        sub_0000000140156260();
    }
    pOptions->bChanged = false;
}
