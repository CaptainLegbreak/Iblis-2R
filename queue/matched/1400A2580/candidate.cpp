extern int g_000000014198C3C0;   // 0x000000014198C3C0
extern int g_000000014198C3C4;   // 0x000000014198C3C4
int sub_00000001400658B0();   // 0x00000001400658B0
int sub_0000000140065940();   // 0x0000000140065940

// Scales a point from the 800x600 layout to the screen, keeping the aspect ratio and centring the layout on the
// wider axis.
// 0x00000001400A2580
void sub_00000001400A2580(int* pX, int* pY)
{
    float fScaleX = (float)sub_00000001400658B0() / (float)g_000000014198C3C0;
    float fScaleY = (float)sub_0000000140065940() / (float)g_000000014198C3C4;
    if ((float)sub_00000001400658B0() / (float)sub_0000000140065940() > 1.0f)
    {
        int nScaled = (int)((float)g_000000014198C3C0 * fScaleY);
        int nOffset = (sub_00000001400658B0() - nScaled) / 2;
        *pX = (int)((float)*pX * fScaleY + (float)nOffset);
        *pY = (int)((float)*pY * fScaleY);
    }
    else
    {
        int nScaled = (int)((float)g_000000014198C3C4 * fScaleX);
        int nOffset = (sub_0000000140065940() - nScaled) / 2;
        *pX = (int)((float)*pX * fScaleX);
        *pY = (int)((float)*pY * fScaleX + (float)nOffset);
    }
}
