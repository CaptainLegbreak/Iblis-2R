// iblis: std:c++17
struct sub_0000000140823E40_Pipe;
int sub_0000000140823E40(sub_0000000140823E40_Pipe* pPipe);   // 0x0000000140823E40
// iblis: differs the caller tests the int it returns
struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_00000001400AAD20();   // 0x00000001400AAD20

// non-original: the verified child lookup, kept in this unit (noinline) so LTCG's knowledge of the registers it
// leaves alone holds across the call.
struct Widget {
    void* virtualTable;
    const char* name;
    unsigned char reserved[72];
    Widget** begin;
    unsigned long long count;
};

// 0x140667600
static __declspec(noinline) Widget* UI_FindDescendantByName(Widget* root, const char* name)
{
    Widget** end = root->begin + root->count;
    for (Widget** it = root->begin; it != end; ++it) {
        Widget* child = *it;
        const char* left = child->name;
        const char* right = name;
        unsigned int a = static_cast<unsigned char>(*left++);
        unsigned int b = static_cast<unsigned char>(*right++);
        while (a) {
            if (a != b)
                goto searchChildren;
            a = static_cast<unsigned char>(*left++);
            b = static_cast<unsigned char>(*right++);
        }
        if (a == b)
            return child;
    searchChildren:
        Widget* match = UI_FindDescendantByName(child, name);
        if (match)
            return match;
    }
    return nullptr;
}



struct Point_140D09E70 { int x, y; };
struct Rect_140D09E70 { union { void* origin; Point_140D09E70 pos; }; Point_140D09E70 size; };

struct Layout_140D09E70
{
    char pad[0x30];
    Layout_140D09E70* parent;               // 0x30
    char pad38[0x1A];
    bool inherit;                           // 0x52
    char pad53[0x1D];
    Rect_140D09E70 rect;                    // 0x70
};

// non-original: the verified GetRect, kept in this unit (noinline) for the same reason.
// 0x0000000140667940
static __declspec(noinline) Rect_140D09E70* sub_0000000140667940(Layout_140D09E70* p, Rect_140D09E70* out)
{
    if (p->inherit)
    {
        Rect_140D09E70 temp;
        sub_0000000140667940(p->parent, &temp);
        out->pos.x = 0;
        out->pos.y = 0;
        out->size.x = temp.size.x;
        out->size.y = temp.size.y;
    }
    else
        *out = p->rect;
    return out;
}

static __forceinline Rect_140D09E70 GetRect_140D09E70(Layout_140D09E70* p)
{
    Rect_140D09E70 rect;
    if (p->inherit)
    {
        Rect_140D09E70 temp;
        sub_0000000140667940(p->parent, &temp);
        rect.pos.x = 0;
        rect.pos.y = 0;
        rect.size.x = temp.size.x;
        rect.size.y = temp.size.y;
    }
    else
        rect = p->rect;
    return rect;
}

struct Panel_140D09E70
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
    virtual void SetOptionA(bool bOn);
    virtual void SetOptionB(bool bOn);
    char pad08[0x48];
    bool bFollowContainer;                  // 0x50
    char pad51[0x1F];
    Rect_140D09E70 rect;                    // 0x70
};

struct Screen_140D09E70
{
    char pad[0x178];
    Panel_140D09E70* pPanel;                // 0x178

    void sub_0000000140D09E70();
};

// Passes the setting on to the panel twice, then (when the panel follows it) copies the "Container" widget's rect
// to the panel.
// 0x0000000140D09E70
void Screen_140D09E70::sub_0000000140D09E70()
{
    Panel_140D09E70* pFirst = pPanel;
    if (!pFirst)
        return;
    pFirst->SetOptionA(sub_0000000140823E40((sub_0000000140823E40_Pipe*)sub_00000001400AAD20()) != 0);
    pPanel->SetOptionB(sub_0000000140823E40((sub_0000000140823E40_Pipe*)sub_00000001400AAD20()) != 0);
    Panel_140D09E70* pTarget = pPanel;
    if (!pTarget->bFollowContainer)
        return;
    Layout_140D09E70* pContainer = (Layout_140D09E70*)UI_FindDescendantByName((Widget*)this, "Container");
    if (!pContainer)
        return;
    Rect_140D09E70 tRect = GetRect_140D09E70(pContainer);
    pTarget->rect.pos.x = tRect.pos.x;
    pTarget->rect.pos.y = tRect.pos.y;
    pTarget->rect.size.x = tRect.size.x;
    pTarget->rect.size.y = tRect.size.y;
}
