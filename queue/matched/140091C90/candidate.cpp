extern int g_000000014189D3E0;   // 0x000000014189D3E0
extern int g_000000014189D3E4;   // 0x000000014189D3E4
int sub_00000001400609B0();   // 0x00000001400609B0
int sub_0000000140060A40();   // 0x0000000140060A40

// Scales a point from the 800x600 layout to the screen, keeping the aspect ratio and centring the layout on the
// wider axis.
// 0x0000000140091C90
void sub_0000000140091C90(int* pX, int* pY)
{
    float fScaleX = (float)sub_00000001400609B0() / (float)g_000000014189D3E0;
    float fScaleY = (float)sub_0000000140060A40() / (float)g_000000014189D3E4;
    if ((float)sub_00000001400609B0() / (float)sub_0000000140060A40() > 1.0f)
    {
        int nScaled = (int)((float)g_000000014189D3E0 * fScaleY);
        int nOffset = (sub_00000001400609B0() - nScaled) / 2;
        *pX = (int)((float)*pX * fScaleY + (float)nOffset);
        *pY = (int)((float)*pY * fScaleY);
    }
    else
    {
        int nScaled = (int)((float)g_000000014189D3E4 * fScaleX);
        int nOffset = (sub_0000000140060A40() - nScaled) / 2;
        *pX = (int)((float)*pX * fScaleX);
        *pY = (int)((float)*pY * fScaleX + (float)nOffset);
    }
}
