struct HWND__;
extern HWND__* g_0000000141E37328;   // 0x0000000141E37328
void sub_0000000140B3BD40(HWND__* hWnd, bool bEnable);   // 0x0000000140B3BD40

// Passes a menu value on to the window as on or off.
// 0x0000000140097400
void sub_0000000140097400(void* pThis, const int* pValue)
{
    sub_0000000140B3BD40(g_0000000141E37328, *pValue != 0);
}
