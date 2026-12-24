// 0x0000000140134C50  reset the input state: clear the eight bindings, the input mode and the cursor position
#include <windows.h>

void sub_00000001405F42B0(void* pBuffer, void* pSource, bool bFlag);   // 0x00000001405F42B0
// iblis: differs the third argument is a one-byte flag here
void sub_0000000140134010();   // 0x0000000140134010
void sub_0000000140134D90();   // 0x0000000140134D90
float sub_0000000140133A10();   // 0x0000000140133A10
void* sub_0000000140060C10();   // 0x0000000140060C10
void sub_0000000140133B10();   // 0x0000000140133B10

struct Binding_0000000140134C50
{
    void* pSource;
    unsigned char aBuffer[0x10];
};

struct UI
{
    char aUnknown000[0xB9];
    bool bB9;                               // 0xB9
};

extern char g_00000001418FACC0[192];   // 0x00000001418FACC0
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern bool g_0000000141DEBB2F;   // 0x0000000141DEBB2F
extern bool g_0000000141DEBB2C;   // 0x0000000141DEBB2C
extern int g_0000000141DEBBA8;   // 0x0000000141DEBBA8
extern float g_0000000141DEBBB0;   // 0x0000000141DEBBB0
extern void* g_0000000141DEBBC8;   // 0x0000000141DEBBC8
extern int g_0000000141DEBBD0;   // 0x0000000141DEBBD0
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern float g_0000000141DEF328;   // 0x0000000141DEF328
extern bool g_0000000141DEBB3C;   // 0x0000000141DEBB3C
extern float g_0000000141DEBB38;   // 0x0000000141DEBB38
extern void* g_0000000141E37328;   // 0x0000000141E37328
extern void* g_0000000141E3F418;   // 0x0000000141E3F418
extern POINT g_0000000141E3F420;   // 0x0000000141E3F420
extern void* g_0000000141DEBB30;   // 0x0000000141DEBB30

// 0x0000000140134C50
void sub_0000000140134C50()
{
    Binding_0000000140134C50* aBindings = (Binding_0000000140134C50*)g_00000001418FACC0;
    for (int i = 0; i < 8; ++i)
        sub_00000001405F42B0(aBindings[i].aBuffer, aBindings[i].pSource, true);
    sub_0000000140134010();

    g_0000000141DEBB2F = false;
    g_0000000141DEBB2C = !g_0000000141DCF25F;
    if (g_0000000141DEBBA8 != 5 && g_0000000141DEBBA8 != 6)
    {
        g_0000000141DEBBB0 = 0.0f;
        g_0000000141DEBBA8 = g_0000000141DCF25F ? 7 : 0;
    }
    sub_0000000140134D90();
    g_0000000141DEBBC8 = nullptr;
    g_0000000141DEBBD0 = 0;
    UI* pUI = g_0000000141E076A8;
    if (pUI)
        g_0000000141DEBB3C = pUI->bB9;
    else
        g_0000000141DEBB3C = g_0000000141DEF328 > 0.0f;
    g_0000000141DEBB38 = sub_0000000140133A10();

    HWND hWnd = (HWND)g_0000000141E37328;
    POINT tCursor;
    GetCursorPos(&tCursor);
    ScreenToClient(hWnd, &tCursor);
    g_0000000141E3F420 = tCursor;
    g_0000000141E3F418 = hWnd;
    g_0000000141DEBB30 = sub_0000000140060C10();
    sub_0000000140133B10();
}
