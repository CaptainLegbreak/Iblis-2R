struct Color_1406754C0
{
    float r, g, b, a;
    Color_1406754C0(float fR, float fG, float fB, float fA) : r(fR), g(fG), b(fB), a(fA) {}
};

struct Widget_1406754C0
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void Draw();
    unsigned char _unk0x08[0x49];
    bool bVisible;                          // 0x51
    unsigned char _unk0x52[0x06];
    Widget_1406754C0** ppChildren;          // 0x58
    unsigned long long nChildren;           // 0x60
    unsigned char _unk0x68[0x100];
    bool bDimBackground;                    // 0x168
};

int sub_00000001400658B0(); // 0x1400658B0
int sub_0000000140065940(); // 0x140065940
void sub_00000001405276D0(int nX, int nY, int nWidth, int nHeight, const Color_1406754C0* pColor);   // 0x00000001405276D0

inline void FillScreen_1406754C0(int nWidth, int nHeight, const Color_1406754C0& tColor)
{
    sub_00000001405276D0(0, 0, nWidth, nHeight, &tColor);
}

// Dims the whole screen when asked, then draws the visible children.
// 0x00000001406754C0
void sub_00000001406754C0(Widget_1406754C0* pWidget)
{
    if (pWidget->bDimBackground)
    {
        Color_1406754C0 tColor(0.0f, 0.0f, 0.0f, 0.5f);
        FillScreen_1406754C0(sub_00000001400658B0(), sub_0000000140065940(), tColor);
    }
    if (pWidget->bVisible)
    {
        Widget_1406754C0** ppEnd = pWidget->ppChildren + pWidget->nChildren;
        for (Widget_1406754C0** ppChild = pWidget->ppChildren; ppChild != ppEnd; ++ppChild)
        {
            if ((*ppChild)->bVisible)
                (*ppChild)->Draw();
        }
    }
}
