struct UI
{
    char pad00[0xB9];
    bool bEnabled;                          // 0xB9
};

struct Widget;
struct WidgetVtbl_140C36860;

struct Widget
{
    WidgetVtbl_140C36860* pVtbl;            // 0x00
    const char* name;                       // 0x08
    Widget* pNext;                          // 0x10
    char pad18[0x51 - 0x18];
    bool visible;                           // 0x51
};

struct WidgetVtbl_140C36860
{
    void* aSlots[11];
    Widget* (*GetFirstChild)(Widget* pThis);   // 0x58
};

struct D2Object140CB0CD0Strc;
struct EnumType_0000000140122310;

extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern float g_0000000141DEF328;   // 0x0000000141DEF328
extern int g_000000014190A1C4;   // 0x000000014190A1C4

Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140
void* sub_00000001405F7C10(D2Object140CB0CD0Strc*, const char*);   // 0x00000001405F7C10
// iblis: differs the same objects under the type names this unit uses
EnumType_0000000140122310* sub_0000000140C5D050();   // 0x0000000140C5D050

struct Point_140C36860
{
    int nX;
    int nY;
};

struct Panel_140C36860
{
    char pad00[0x70];
    int nX;                                 // 0x70
    int nY;                                 // 0x74
    char pad78[0x168 - 0x78];
    Point_140C36860 tSkillUpPos;            // 0x168
    Point_140C36860 tClassicPos;            // 0x170
    Point_140C36860 tDefaultPos;            // 0x178

    void UpdatePosition();
};

__forceinline void SetPos(Panel_140C36860* pPanel, Point_140C36860 tPos)
{
    pPanel->nX = tPos.nX;
    pPanel->nY = tPos.nY;
}

// Places the panel: beside the skill-up button when the new HUD shows it, otherwise at its default place, or at its
// classic place under the classic HUD.
// 0x0000000140C36860
void Panel_140C36860::UpdatePosition()
{
    UI* pUI = g_0000000141E076A8;
    bool bNewHud = pUI ? pUI->bEnabled : g_0000000141DEF328 > 0.0f;
    if (bNewHud)
    {
        if (pUI)
        {
            Widget* pHud = sub_0000000140620140(pUI, "HUDPanel");
            if (pHud && pHud->visible)
            {
                Widget* pSkillUp = (Widget*)sub_00000001405F7C10((D2Object140CB0CD0Strc*)pHud, "SkillUp");
                if (!pSkillUp)
                    return;
                Widget* pTarget = (Widget*)sub_0000000140C5D050();
                for (Widget* p = pSkillUp->pVtbl->GetFirstChild(pSkillUp); p; p = p->pNext)
                {
                    if (p == pTarget)
                    {
                        if (pSkillUp->visible)
                            SetPos(this, tSkillUpPos);
                        else
                            SetPos(this, tDefaultPos);
                        break;
                    }
                }
                return;
            }
        }
        SetPos(this, tDefaultPos);
        return;
    }
    if (g_000000014190A1C4)
    {
        SetPos(this, tDefaultPos);
        return;
    }
    SetPos(this, tClassicPos);
}
