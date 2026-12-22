// Refreshes a choice widget: its "TextBox" child (when it is one) gets the colour for the current state and either
// keeps its own text or is cleared into this widget's text; the focus widget gets the state's value; visible
// children are refreshed.
// Known code of a callee: like the image's link step, the compiler then knows which registers it leaves alone.
namespace Known_14067E930
{
struct Choice;
struct FocusState {
    unsigned char pad[376];
    Choice* current;
};
struct UI {
    unsigned char pad[208];
    FocusState* group;
};
struct List {
    unsigned char pad[328];
    int selected;
};
struct OptionalSelection {
    unsigned char pad[280];
    int value;
    bool valid;
};
struct Choice {
    unsigned char pad[1372];
    int index;
    unsigned char gap[56];
    List* list;
    OptionalSelection* selection;
};
extern UI* g_0000000141EF6910; // 0x141EF6910

// 0x14067E930
static __declspec(noinline) bool sub_000000014067E930(Choice* choice)
{
    bool selected = false;
    if (choice->list)
        selected = choice->list->selected == choice->index;
    else if (choice->selection)
        selected = (choice->selection->valid ? choice->selection->value : -1) == choice->index;
    return selected || g_0000000141EF6910->group->current == choice;
}

}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct Param2_140069E00 { unsigned long long value; };
String_140035890* sub_0000000140069E00(String_140035890* pString, const char* pText, Param2_140069E00 nCount);   // 0x0000000140069E00
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct LocalString_14067E7B0 : String_140035890
{
    LocalString_14067E7B0(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    ~LocalString_14067E7B0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct WidgetType
{
    unsigned char reserved[16];
    WidgetType* parent;
};
WidgetType* sub_0000000140675C90();   // 0x0000000140675C90

struct Color_14067E7B0
{
    float a[4];
};

struct Widget;
struct Choice;
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667600
Widget* sub_000000014067E300(Widget* root);   // 0x000000014067E300

struct Panel_14067E7B0
{
    virtual void V00(); virtual void V01(); virtual void Refresh(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10();
    virtual WidgetType* GetType();          // +0x58

    char unk0x08[0x48];
    bool bVisible;                          // 0x50
    Panel_14067E7B0** ppChildren;           // 0x58
    unsigned long long nChildren;           // 0x60
    char unk0x68[0x20];
    String_140035890 tText;                 // 0x88
    char unk0xB0[0xC];
    Color_14067E7B0 tColor;                 // 0xBC
    char unk0xCC[0x12B];
    bool bKeepText;                         // 0x1F7
    char unk0x1F8[0x570 - 0x1F8];
    String_140035890 tLabel;                // 0x570
    char unk0x598[0x830 - 0x598];
    Color_14067E7B0 aColors[2];             // 0x830
    int aValues[2];                         // 0x850

    void sub_000000014067E7B0();
};

struct Focus_14067E7B0
{
    char unk0x00[0x90];
    int nValue;                             // 0x90
};

inline bool IsA_14067E7B0(Panel_14067E7B0* pBox, WidgetType* pWanted)
{
    for (WidgetType* pType = pBox->GetType(); pType; pType = pType->parent)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}

// 0x000000014067E7B0
void Panel_14067E7B0::sub_000000014067E7B0()
{
    Panel_14067E7B0* pBox = (Panel_14067E7B0*)UI_FindDescendantByName((Widget*)this, "TextBox");
    if (pBox && IsA_14067E7B0(pBox, sub_0000000140675C90()))
    {
        pBox->tColor = aColors[Known_14067E930::sub_000000014067E930((Known_14067E930::Choice*)this)];
        if (pBox->bKeepText)
            sub_0000000140069E00(&tLabel, pBox->tText.pData, Param2_140069E00{ pBox->tText.nSize });
        else
        {
            LocalString_14067E7B0 tEmpty(g_00000001415F6C40, 0);
            sub_0000000140069E00(&tLabel, tEmpty.pData, Param2_140069E00{ tEmpty.nSize });
        }
    }
    if (Focus_14067E7B0* pFocus = (Focus_14067E7B0*)sub_000000014067E300((Widget*)this))
        pFocus->nValue = Known_14067E930::sub_000000014067E930((Known_14067E930::Choice*)this) ? aValues[1] : aValues[0];
    if (bVisible)
    {
        for (Panel_14067E7B0** pp = ppChildren, **ppEnd = ppChildren + nChildren; pp != ppEnd; ++pp)
        {
            if ((*pp)->bVisible)
                (*pp)->Refresh();
        }
    }
}
