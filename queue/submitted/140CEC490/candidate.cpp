struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* parent;                     // 0x10
};

struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual WidgetType* GetType();          // +0x58
};
struct UI;
extern UI* g_0000000141EF6910;    // 0x0000000141EF6910
// static: LTCG knew nothing else takes this flag's address, so its compare is scheduled above the two stores
static char g_0000000141EBE4B7;   // 0x0000000141EBE4B7

Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60
WidgetType* sub_0000000140CC7E50();   // 0x0000000140CC7E50
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it

struct Text_140CEC490
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    char unk0x10[0x18];

    void Clear()
    {
        pData[0] = 0; nSize = 0;
    }
};

struct Panel_140CEC490
{
    char unk0x000[0x90];
    Text_140CEC490 aTexts[5];               // 0x090
    int n158;                               // 0x158
    char unk0x15C[0x1A0 - 0x15C];
    Widget* pProfilePanel;                  // 0x1A0
    char* pProfile;                         // 0x1A8
};

// Finds the named UI panel when its type is, or derives from, the wanted one.
template <WidgetType* (*pfnType)()>
inline Widget* FindTyped_140CEC490(const char* szName)
{
    if (g_0000000141EF6910)
    {
        Widget* pPanel = sub_000000014068FC60(g_0000000141EF6910, szName);
        if (pPanel)
        {
            WidgetType* pWanted = pfnType();
            for (WidgetType* pType = pPanel->GetType(); pType; pType = pType->parent)
            {
                if (pType == pWanted)
                    return pPanel;
            }
        }
    }
    return nullptr;
}

// Links the loot filter profile panel and, outside 0x141EBE4B7's mode, clears the five texts and the counter.
// 0x0000000140CEC490
void sub_0000000140CEC490(Panel_140CEC490* pThis)
{
    Widget* pPanel = FindTyped_140CEC490<sub_0000000140CC7E50>("LootFilterProfilePanel");
    pThis->pProfilePanel = pPanel;
    pThis->pProfile = (char*)pPanel + 0x168;
    if (!g_0000000141EBE4B7)
    {
        pThis->n158 = 0;
        for (int i = 0; i < 5; ++i)
            pThis->aTexts[i].Clear();
    }
}
