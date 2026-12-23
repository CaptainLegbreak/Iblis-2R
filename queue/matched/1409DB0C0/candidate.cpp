struct Unk1409DB0C0Out
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
};

struct Unk1409DB0C0Arg
{
    char unk0x00[0x60];
    int n60;                                // 0x60
    char unk0x64[0x98 - 0x64];
    char a98[1];                            // 0x98
};

struct Unk1409DB0C0
{
    char unk0x00[0x20];
    int n20;                                // 0x20
};

struct Polygon_1409D92D0;
struct Rect_1409D92D0;
void sub_00000001409D92D0(const Polygon_1409D92D0* pPolygon, Rect_1409D92D0* pRect);   // 0x00000001409D92D0

// 0x00000001409DB0C0
void sub_00000001409DB0C0(Unk1409DB0C0* pThis, Unk1409DB0C0Arg* pArg, Unk1409DB0C0Out* pOut)
{
    *pOut = {};
    if (pArg->n60 == pThis->n20)
        sub_00000001409D92D0((const Polygon_1409D92D0*)pArg->a98, (Rect_1409D92D0*)pOut);
}
