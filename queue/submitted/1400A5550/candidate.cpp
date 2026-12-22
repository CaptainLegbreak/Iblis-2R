struct HWND__;
extern "C" __declspec(dllimport) long long GetWindowLongPtrW(HWND__* hWnd, int nIndex);

struct WindowData_1400A5550
{
    unsigned char pad00[0x7C];
    int nMode;   // 0x7C
};

struct Object_1408241E0;
struct Refreshable_1400A5550
{
    virtual void Slot0();
    virtual void Refresh();   // 0x08
};

static void* g_0000000141F26598;   // 0x0000000141F26598
extern char g_0000000141D0B630[];   // 0x0000000141D0B630
void sub_00000001408DD990(void* pSetting, int nValue);   // 0x00000001408DD990
void* sub_00000001400A46A0();   // 0x00000001400A46A0
// iblis: differs this unit uses the type it needs of it
void* sub_00000001400A5720();   // 0x00000001400A5720
// iblis: differs this unit uses the type it needs of it
void sub_00000001408241E0(Object_1408241E0* pObject);   // 0x00000001408241E0

static inline WindowData_1400A5550* GetData_1400A5550(HWND__* hWnd)
{
    return (WindowData_1400A5550*)GetWindowLongPtrW(hWnd, -21);   // GWLP_USERDATA
}

static inline unsigned int GetMode_1400A5550()
{
    HWND__* hWnd = (HWND__*)g_0000000141F26598;
    return GetData_1400A5550(hWnd)->nMode ? GetData_1400A5550(hWnd)->nMode : 0;
}

// Switches the window mode when it changes, then refreshes both views.
// 0x00000001400A5550
void sub_00000001400A5550(unsigned int nMode)
{
    if (GetMode_1400A5550() == nMode)
        return;
    sub_00000001408DD990(g_0000000141D0B630, nMode);
    Refreshable_1400A5550* pFirst = (Refreshable_1400A5550*)sub_00000001400A46A0();
    pFirst->Refresh();
    sub_00000001408241E0((Object_1408241E0*)pFirst);
    Refreshable_1400A5550* pSecond = (Refreshable_1400A5550*)sub_00000001400A5720();
    pSecond->Refresh();
    sub_00000001408241E0((Object_1408241E0*)pSecond);
}
