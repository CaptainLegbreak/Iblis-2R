struct Vec2_141032520
{
    float x;
    float y;
    Vec2_141032520 operator*(float f) const { Vec2_141032520 t; t.x = x * f; t.y = y * f; return t; }
};

struct View_141032520
{
    unsigned char pad00[0x08];
    Vec2_141032520 tSize;        // 0x08
    Vec2_141032520 tScaled;      // 0x10
    float fScale;                // 0x18
    int bKeepSize;               // 0x1C
    unsigned char pad20[0x58 - 0x20];
    int nPending;                // 0x58
};

void sub_00000001410335F0(View_141032520* pView, int nPending);   // 0x00000001410335F0
extern float g_0000000142068548;   // 0x0000000142068548

// 0x0000000141032520
void sub_0000000141032520(View_141032520* pView)
{
    if (pView->nPending)
    {
        sub_00000001410335F0(pView, pView->nPending);
        pView->nPending = 0;
    }
    float fScale = pView->fScale;
    if (fScale != 0.0f)
    {
        pView->tScaled = pView->tSize * (1.0f / fScale);
        return;
    }
    float fDefault = g_0000000142068548;
    pView->tScaled.x = fDefault;
    pView->tScaled.y = fDefault;
    if (!pView->bKeepSize)
    {
        pView->tSize.x = fDefault;
        pView->tSize.y = fDefault;
    }
}
