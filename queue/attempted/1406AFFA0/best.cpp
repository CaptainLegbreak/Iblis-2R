struct Point_1406AFFA0
{
    int x;
    int y;
};

struct Rect_1406AFFA0
{
    union
    {
        void* pOrigin;
        Point_1406AFFA0 tPos;
    };
    Point_1406AFFA0 tSize;
};

struct Widget_1406AFFA0
{
    char pad00[0x30];
    Widget_1406AFFA0* pParent;              // 0x30
    char pad38[0x52 - 0x38];
    bool bInherit;                          // 0x52
    char pad53[0x70 - 0x53];
    Rect_1406AFFA0 tRect;                   // 0x70
    char pad80[0xD8 - 0x80];
    Widget_1406AFFA0* pOther;               // 0xD8
    int nOrientation;                       // 0xE0

    Rect_1406AFFA0 sub_0000000140667940();   // 0x0000000140667940

    // A widget that inherits its rect takes its parent's size.
    __forceinline void GetRect(Rect_1406AFFA0* pOut)
    {
        if (bInherit)
        {
            Rect_1406AFFA0 tParent = pParent->sub_0000000140667940();
            pOut->tSize.x = tParent.tSize.x;
            pOut->tSize.y = tParent.tSize.y;
        }
        else
            *pOut = tRect;
    }
};

// Returns how much larger the widget is than its linked widget, in height for orientation 2 and in width otherwise.
// 0x00000001406AFFA0
int sub_00000001406AFFA0(Widget_1406AFFA0* pWidget)
{
    Rect_1406AFFA0 tRect;
    Rect_1406AFFA0 tOther;
    if (pWidget->nOrientation == 2)
    {
        pWidget->GetRect(&tRect);
        pWidget->pOther->GetRect(&tOther);
        return tRect.tSize.y - tOther.tSize.y;
    }
    pWidget->GetRect(&tRect);
    pWidget->pOther->GetRect(&tOther);
    return tRect.tSize.x - tOther.tSize.x;
}
