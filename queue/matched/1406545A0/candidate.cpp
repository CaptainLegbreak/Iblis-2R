struct Color_140605C10
{
    float r, g, b, a;
    Color_140605C10(float fR, float fG, float fB, float fA) : r(fR), g(fG), b(fB), a(fA) {}
};
struct Size_14057AE80
{
    int nWidth;
    int nHeight;
};
Size_14057AE80 sub_00000001405E63E0();   // 0x00000001405E63E0
void sub_00000001404B8E00(int nX, int nY, int nWidth, int nHeight, const Color_140605C10* pColor);   // 0x00000001404B8E00
void sub_00000001404DBA70();   // 0x00000001404DBA70
struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140098CC0();   // 0x0000000140098CC0
struct sub_00000001407B2D20_Pipe;
int sub_00000001407B2D20(sub_00000001407B2D20_Pipe* pPipe);   // 0x00000001407B2D20
// iblis: differs only passed on to 0x1407B2D20 here, so the setting type is not needed

struct Drawable_1406545A0
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void Draw();
};

struct Widget_1406545A0
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void Draw();
    unsigned char _unk0x08[0x49];
    bool bVisible;                          // 0x51
    unsigned char _unk0x52[0x06];
    Widget_1406545A0** ppChildren;          // 0x58
    unsigned long long nChildren;           // 0x60
    unsigned char _unk0x68[0x28];
    bool bActive;                           // 0x90
    unsigned char _unk0x91[0x6F];
    Drawable_1406545A0 tBackground;         // 0x100
    unsigned char _unk0x108[0x228];
    Drawable_1406545A0 tOverlay;            // 0x330
    unsigned char _unk0x338[0x49];
    bool bOverlay;                          // 0x381

    void sub_00000001406545A0();
};

// Draws the active screen: clears it to opaque black, flushes, then the background (when the setting allows),
// the overlay when shown, and the visible children.
// 0x00000001406545A0
void Widget_1406545A0::sub_00000001406545A0()
{
    if (!bActive)
        return;
    Size_14057AE80 tSize = sub_00000001405E63E0();
    Color_140605C10 tColor(0.0f, 0.0f, 0.0f, 1.0f);
    sub_00000001404B8E00(0, 0, tSize.nWidth, tSize.nHeight, &tColor);
    sub_00000001404DBA70();
    if (sub_00000001407B2D20(reinterpret_cast<sub_00000001407B2D20_Pipe*>(sub_0000000140098CC0())))
        tBackground.Draw();
    if (bOverlay)
        tOverlay.Draw();
    if (bVisible)
    {
        Widget_1406545A0** ppEnd = ppChildren + nChildren;
        for (Widget_1406545A0** ppChild = ppChildren; ppChild != ppEnd; ++ppChild)
        {
            if ((*ppChild)->bVisible)
                (*ppChild)->Draw();
        }
    }
}
