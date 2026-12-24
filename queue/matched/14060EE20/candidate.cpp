// Refreshes a choice widget: its "TextBox" child (when it is one) gets the colour for the current state and either
// keeps its own text or is cleared into this widget's text; the focus widget gets the state's value; visible
// children are refreshed.
// Known code of a callee: like the image's link step, the compiler then knows which registers it leaves alone.
namespace Known_14060EFA0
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
extern UI* g_0000000141E076A8; // 0x141E076A8

// 0x14060EFA0
static __declspec(noinline) bool sub_000000014060EFA0(Choice* choice)
{
    bool selected = false;
    if (choice->list)
        selected = choice->list->selected == choice->index;
    else if (choice->selection)
        selected = (choice->selection->valid ? choice->selection->value : -1) == choice->index;
    return selected || g_0000000141E076A8->group->current == choice;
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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct Param2_1400648B0 { unsigned long long value; };
String_1400357E0* sub_00000001400648B0(String_1400357E0* pString, const char* pText, Param2_1400648B0 nCount);   // 0x00000001400648B0

struct LocalString_14060EE20 : String_1400357E0
{
    LocalString_14060EE20(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    ~LocalString_14060EE20()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct WidgetType
{
    unsigned char reserved[16];
    WidgetType* parent;
};
WidgetType* sub_00000001406063D0();   // 0x00000001406063D0

struct Color_14060EE20
{
    float a[4];
};

struct Widget;
struct Choice;
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
Widget* sub_000000014060E970(Widget* root);   // 0x000000014060E970

struct Panel_14060EE20
{
    virtual void V00(); virtual void V01(); virtual void Refresh(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10();
    virtual WidgetType* GetType();          // +0x58

    char unk0x08[0x48];
    bool bVisible;                          // 0x50
    Panel_14060EE20** ppChildren;           // 0x58
    unsigned long long nChildren;           // 0x60
    char unk0x68[0x20];
    String_1400357E0 tText;                 // 0x88
    char unk0xB0[0xC];
    Color_14060EE20 tColor;                 // 0xBC
    char unk0xCC[0x12B];
    bool bKeepText;                         // 0x1F7
    char unk0x1F8[0x570 - 0x1F8];
    String_1400357E0 tLabel;                // 0x570
    char unk0x598[0x830 - 0x598];
    Color_14060EE20 aColors[2];             // 0x830
    int aValues[2];                         // 0x850

    void sub_000000014060EE20();
};

struct Focus_14060EE20
{
    char unk0x00[0x90];
    int nValue;                             // 0x90
};

inline bool IsA_14060EE20(Panel_14060EE20* pBox, WidgetType* pWanted)
{
    for (WidgetType* pType = pBox->GetType(); pType; pType = pType->parent)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}

// 0x000000014060EE20
void Panel_14060EE20::sub_000000014060EE20()
{
    Panel_14060EE20* pBox = (Panel_14060EE20*)UI_FindDescendantByName((Widget*)this, "TextBox");
    if (pBox && IsA_14060EE20(pBox, sub_00000001406063D0()))
    {
        pBox->tColor = aColors[Known_14060EFA0::sub_000000014060EFA0((Known_14060EFA0::Choice*)this)];
        if (pBox->bKeepText)
            sub_00000001400648B0(&tLabel, pBox->tText.pData, Param2_1400648B0{ pBox->tText.nSize });
        else
        {
            LocalString_14060EE20 tEmpty("", 0);
            sub_00000001400648B0(&tLabel, tEmpty.pData, Param2_1400648B0{ tEmpty.nSize });
        }
    }
    if (Focus_14060EE20* pFocus = (Focus_14060EE20*)sub_000000014060E970((Widget*)this))
        pFocus->nValue = Known_14060EFA0::sub_000000014060EFA0((Known_14060EFA0::Choice*)this) ? aValues[1] : aValues[0];
    if (bVisible)
    {
        for (Panel_14060EE20** pp = ppChildren, **ppEnd = ppChildren + nChildren; pp != ppEnd; ++pp)
        {
            if ((*pp)->bVisible)
                (*pp)->Refresh();
        }
    }
}
