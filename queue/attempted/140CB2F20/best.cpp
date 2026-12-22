struct UI
{
    char pad00[0xB9];
    bool bEnabled;                          // 0xB9
};

struct Widget;
struct WidgetVtbl_140CB2F20;

struct Widget
{
    WidgetVtbl_140CB2F20* pVtbl;            // 0x00
    const char* name;                       // 0x08
    Widget* pNext;                          // 0x10
    char pad18[0x51 - 0x18];
    bool visible;                           // 0x51
};

struct WidgetVtbl_140CB2F20
{
    void* aSlots[11];
    Widget* (*GetFirstChild)(Widget* pThis);   // 0x58
};

struct D2Object140D33A80Strc;
struct EnumType_000000014014D5A0;

extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern float g_0000000141EDE590;   // 0x0000000141EDE590
extern int g_00000001419F525C;   // 0x00000001419F525C

Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60
void* sub_0000000140667550(D2Object140D33A80Strc*, const char*);   // 0x0000000140667550
EnumType_000000014014D5A0* sub_0000000140CDD760();   // 0x0000000140CDD760

struct Point_140CB2F20
{
    int nX;
    int nY;
};

struct Panel_140CB2F20
{
    char pad00[0x70];
    int nX;                                 // 0x70
    int nY;                                 // 0x74
    char pad78[0x168 - 0x78];
    Point_140CB2F20 tSkillUpPos;            // 0x168
    Point_140CB2F20 tClassicPos;            // 0x170
    Point_140CB2F20 tDefaultPos;            // 0x178

    void UpdatePosition();
};

__forceinline void SetPos(Panel_140CB2F20* pPanel, Point_140CB2F20 tPos)
{
    pPanel->nX = tPos.nX;
    pPanel->nY = tPos.nY;
}

// Places the panel: beside the skill-up button when the new HUD shows it, otherwise at its default place, or at its
// classic place under the classic HUD.
// 0x0000000140CB2F20
void Panel_140CB2F20::UpdatePosition()
{
    UI* pUI = g_0000000141EF6910;
    bool bNewHud = pUI ? pUI->bEnabled : g_0000000141EDE590 > 0.0f;
    if (bNewHud)
    {
        if (pUI)
        {
            Widget* pHud = sub_000000014068FC60(pUI, "HUDPanel");
            if (pHud && pHud->visible)
            {
                Widget* pSkillUp = (Widget*)sub_0000000140667550((D2Object140D33A80Strc*)pHud, "SkillUp");
                if (!pSkillUp)
                    return;
                Widget* pTarget = (Widget*)sub_0000000140CDD760();
                for (Widget* p = pSkillUp->pVtbl->GetFirstChild(pSkillUp); p; p = p->pNext)
                {
                    if (p == pTarget)
                    {
                        Point_140CB2F20 tPos = pSkillUp->visible ? tSkillUpPos : tDefaultPos;
                        nX = tPos.nX;
                        nY = tPos.nY;
                        break;
                    }
                }
                return;
            }
        }
    }
    else if (!g_00000001419F525C)
    {
        SetPos(this, tClassicPos);
        return;
    }
    SetPos(this, tDefaultPos);
}
