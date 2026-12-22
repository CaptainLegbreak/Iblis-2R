struct Color_1406754C0
{
    float r, g, b, a;
    Color_1406754C0(float fR, float fG, float fB, float fA) : r(fR), g(fG), b(fB), a(fA) {}
};
struct Size_1405E9A20
{
    int nWidth;
    int nHeight;
};
Size_1405E9A20 sub_0000000140655D10();   // 0x0000000140655D10
void sub_00000001405276D0(int nX, int nY, int nWidth, int nHeight, const Color_1406754C0* pColor);   // 0x00000001405276D0
void sub_000000014054A2D0();   // 0x000000014054A2D0
struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_00000001400A9890();   // 0x00000001400A9890
struct sub_0000000140823E40_Pipe;
int sub_0000000140823E40(sub_0000000140823E40_Pipe* pPipe);   // 0x0000000140823E40
// iblis: differs only passed on to 0x140823E40 here, so the setting type is not needed

struct Drawable_1406C3E80
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void Draw();
};

struct Widget_1406C3E80
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void Draw();
    unsigned char _unk0x08[0x49];
    bool bVisible;                          // 0x51
    unsigned char _unk0x52[0x06];
    Widget_1406C3E80** ppChildren;          // 0x58
    unsigned long long nChildren;           // 0x60
    unsigned char _unk0x68[0x28];
    bool bActive;                           // 0x90
    unsigned char _unk0x91[0x6F];
    Drawable_1406C3E80 tBackground;         // 0x100
    unsigned char _unk0x108[0x228];
    Drawable_1406C3E80 tOverlay;            // 0x330
    unsigned char _unk0x338[0x49];
    bool bOverlay;                          // 0x381

    void sub_00000001406C3E80();
};

// Draws the active screen: clears it to opaque black, flushes, then the background (when the setting allows),
// the overlay when shown, and the visible children.
// 0x00000001406C3E80
void Widget_1406C3E80::sub_00000001406C3E80()
{
    if (!bActive)
        return;
    Size_1405E9A20 tSize = sub_0000000140655D10();
    Color_1406754C0 tColor(0.0f, 0.0f, 0.0f, 1.0f);
    sub_00000001405276D0(0, 0, tSize.nWidth, tSize.nHeight, &tColor);
    sub_000000014054A2D0();
    if (sub_0000000140823E40(reinterpret_cast<sub_0000000140823E40_Pipe*>(sub_00000001400A9890())))
        tBackground.Draw();
    if (bOverlay)
        tOverlay.Draw();
    if (bVisible)
    {
        Widget_1406C3E80** ppEnd = ppChildren + nChildren;
        for (Widget_1406C3E80** ppChild = ppChildren; ppChild != ppEnd; ++ppChild)
        {
            if ((*ppChild)->bVisible)
                (*ppChild)->Draw();
        }
    }
}
