struct Widget;
struct Panel {
    unsigned char reserved[1088];
    Widget* widget;
};
Panel* sub_0000000140156960(); // 0x140156960
struct Handler_1406016E0;
void sub_00000001406016E0(Handler_1406016E0* pThis, int nValue);   // 0x00000001406016E0
void sub_00000001401B1520(); // 0x1401B1520

// 0x14019AF10
void sub_000000014019AF10()
{
    sub_00000001401B1520();
    Panel* panel = sub_0000000140156960();
    if (panel && panel->widget)
        sub_00000001406016E0((Handler_1406016E0*)panel->widget, 4);
}
