struct HWND__;
extern "C" __declspec(dllimport) long long GetWindowLongPtrW(HWND__* hWnd, int nIndex);

struct WindowData_140094C50
{
    unsigned char pad00[0x7C];
    int nMode;   // 0x7C
};

struct Object_1407B30C0;
struct Refreshable_140094C50
{
    virtual void Slot0();
    virtual void Refresh();   // 0x08
};

static void* g_0000000141E37328;   // 0x0000000141E37328
extern char g_0000000141C1C460[];   // 0x0000000141C1C460
void sub_000000014086C490(void* pSetting, int nValue);   // 0x000000014086C490
void* sub_0000000140093DA0();   // 0x0000000140093DA0
// iblis: differs this unit uses the type it needs of it
void* sub_0000000140094E20();   // 0x0000000140094E20
// iblis: differs this unit uses the type it needs of it
void sub_00000001407B30C0(Object_1407B30C0* pObject);   // 0x00000001407B30C0

static inline WindowData_140094C50* GetData_140094C50(HWND__* hWnd)
{
    return (WindowData_140094C50*)GetWindowLongPtrW(hWnd, -21);   // GWLP_USERDATA
}

static inline unsigned int GetMode_140094C50()
{
    HWND__* hWnd = (HWND__*)g_0000000141E37328;
    return GetData_140094C50(hWnd)->nMode ? GetData_140094C50(hWnd)->nMode : 0;
}

// Switches the window mode when it changes, then refreshes both views.
// 0x0000000140094C50
void sub_0000000140094C50(unsigned int nMode)
{
    if (GetMode_140094C50() == nMode)
        return;
    sub_000000014086C490(g_0000000141C1C460, nMode);
    Refreshable_140094C50* pFirst = (Refreshable_140094C50*)sub_0000000140093DA0();
    pFirst->Refresh();
    sub_00000001407B30C0((Object_1407B30C0*)pFirst);
    Refreshable_140094C50* pSecond = (Refreshable_140094C50*)sub_0000000140094E20();
    pSecond->Refresh();
    sub_00000001407B30C0((Object_1407B30C0*)pSecond);
}
