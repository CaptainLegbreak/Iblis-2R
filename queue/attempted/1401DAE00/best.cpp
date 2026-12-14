struct Point { int x, y; };
struct sub_00000001401F2EB0_Object;

struct Widget_1401DAE00;
float sub_0000000140189160(Widget_1401DAE00* pWidget);   // 0x0000000140189160

struct Child_1401DAE00 { char pad[1]; };
Point* sub_0000000140663EB0(Child_1401DAE00*, Point*, int);   // 0x0000000140663EB0
bool sub_000000014021BED0(Widget_1401DAE00* pObj);   // 0x000000014021BED0

struct Widget_1401DAE00
{
    char pad000[0x30];
    Widget_1401DAE00* pParent;              // 0x30
    char pad038[0x80 - 0x38];
    float fScale;                           // 0x80
    char pad084[0x650 - 0x84];
    Child_1401DAE00 tChild;                 // 0x650
    char pad651[0x6A0 - 0x651];
    bool bEnabled;                          // 0x6A0
    char pad6A1[3];
    int nLevel;                             // 0x6A4
};

// 0x00000001401DAE00
int sub_00000001401DAE00(Widget_1401DAE00* pWidget)
{
    int nValue = 0;
    if (pWidget->bEnabled && pWidget->nLevel > 4 && !sub_000000014021BED0(pWidget))
    {
        Point tTemp;
        nValue = sub_0000000140663EB0(&pWidget->tChild, &tTemp, 0)->y;
    }
    float fScale = (pWidget->pParent ? sub_0000000140189160(pWidget->pParent) : 1.0f) * pWidget->fScale;
    return (int)(fScale * (float)nValue);
}
