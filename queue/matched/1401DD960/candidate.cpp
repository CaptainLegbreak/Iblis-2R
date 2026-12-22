struct Widget;
struct Panel {
    unsigned char reserved[1088];
    Widget* widget;
};
Panel* sub_000000014018B0C0(); // 0x14018B0C0
struct Handler_140670F90;
void sub_0000000140670F90(Handler_140670F90* pThis, int nValue);   // 0x0000000140670F90
void sub_00000001401F3D10(); // 0x1401F3D10

// 0x1401DD960
void sub_00000001401DD960()
{
    sub_00000001401F3D10();
    Panel* panel = sub_000000014018B0C0();
    if (panel && panel->widget)
        sub_0000000140670F90((Handler_140670F90*)panel->widget, 4);
}
