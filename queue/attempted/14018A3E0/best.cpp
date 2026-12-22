struct Widget
{
    char aPad[0x51];
    bool visible;                      // 0x51
};
struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60

void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00

struct Target_0000000140CB3B10
{
    char pad000[0x88];
    char tName[0x18];                       // 0x88
};
void sub_00000001406770C0(Target_0000000140CB3B10* pTarget);   // 0x00000001406770C0

// A list of entries the user switches between.
struct List_14018A3E0
{
    char pad000[0x558];
    int nCount;                             // 0x558
    char pad55C[0xE08 - 0x55C];
    Target_0000000140CB3B10* aEntries[1];   // 0xE08
};
void sub_000000014066A870(List_14018A3E0* pList, int nIndex, bool bSelect);   // 0x000000014066A870
void sub_000000014066AA10(List_14018A3E0* pList);   // 0x000000014066AA10

struct Text_14018A3E0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct Options_14018A3E0
{
    char pad0[4];
    bool bChanged;                          // 0x04
};

// What an insert hands back: where the entry is and whether it is new.
struct Inserted_14018A3E0
{
    void* pNode;
    bool bInserted;
};

struct Names_14018A3E0
{
    Inserted_14018A3E0 sub_000000014018B130(void* pKey, int* pIndex);   // 0x000000014018B130
};

struct Changes_14018A3E0
{
    Inserted_14018A3E0 sub_000000014018B2D0(int* pIndex, Options_14018A3E0* pOptions);   // 0x000000014018B2D0
};

struct Switcher_14018A3E0
{
    char pad000[0x448];
    List_14018A3E0* pList;                  // 0x448
    List_14018A3E0* pSwitcherList;          // 0x450
    Names_14018A3E0 tNames;                 // 0x458
    char pad459[0x468 - 0x459];
    unsigned long long nIndex;              // 0x468
    char pad470[0x478 - 0x470];
    Changes_14018A3E0 tChanges;             // 0x478

    void sub_000000014018A9C0();   // 0x000000014018A9C0
    void sub_000000014018A3E0(void* pKey, const Text_14018A3E0* pText, Options_14018A3E0* pOptions);
};

// Renames the selected entry of the visible list, records it, and records the options when they changed; the options
// are marked unchanged afterwards.
// 0x000000014018A3E0
void Switcher_14018A3E0::sub_000000014018A3E0(void* pKey, const Text_14018A3E0* pText, Options_14018A3E0* pOptions)
{
    List_14018A3E0* pShown;
    Widget* pWidget;
    if (g_0000000141EF6910 && (pWidget = sub_000000014068FC60(g_0000000141EF6910, "UISwitcher")) != nullptr && pWidget->visible)
        pShown = pSwitcherList;
    else
        pShown = pList;
    if (pShown && nIndex <= (unsigned long long)(long long)pShown->nCount)
    {
        int nSelected = (int)nIndex;
        sub_000000014066A870(pShown, nSelected, true);
        if (Target_0000000140CB3B10* pEntry = pShown->aEntries[nSelected])
        {
            sub_0000000140069E00(pEntry->tName, pText->pData, pText->nSize);
            sub_00000001406770C0(pEntry);
            sub_000000014066AA10(pShown);
        }
        Inserted_14018A3E0 tResult = tNames.sub_000000014018B130(pKey, &nSelected);
        if (pOptions->bChanged)
            tResult = tChanges.sub_000000014018B2D0(&nSelected, pOptions);
        sub_000000014018A9C0();
    }
    pOptions->bChanged = false;
}
