// 0x00000001414E1850
// D2R-only widget code: sizes the widget to the size of its child at +0xA8 (0x140858890 returns it by value, then
// 0x1408574D0 applies it). Written from the disassembly.

struct WidgetSize
{
    int nWidth;
    int nHeight;
};

struct WidgetChild
{
    WidgetSize sub_0000000140858890(int nFlags);   // 0x0000000140858890
};

struct Widget_1414E1850
{
    unsigned char pad000[0xA8];
    WidgetChild tChild;                                // +0xA8

    void sub_00000001408574D0(const WidgetSize& tSize);   // 0x00000001408574D0
    void sub_00000001414E1850();
};

// 0x00000001414E1850
void Widget_1414E1850::sub_00000001414E1850()
{
    sub_00000001408574D0(tChild.sub_0000000140858890(0));
}
