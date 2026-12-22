extern void* g_0000000141F26598;   // 0x0000000141F26598
struct HWND__;
void sub_0000000140BB5C30(HWND__* hWnd, bool bEnable);   // 0x0000000140BB5C30

// 0x00000001400A7F50
void sub_00000001400A7F50(void* pUnused, const int* pValue)
{
    sub_0000000140BB5C30((HWND__*)g_0000000141F26598, *pValue != 0);
}
