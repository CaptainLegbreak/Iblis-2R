// 0x0000000140160E40  reset the input state: clear the eight bindings, the input mode and the cursor position
#include <windows.h>

void sub_0000000140663BF0(void* pBuffer, void* pSource, bool bFlag);   // 0x0000000140663BF0
// iblis: differs the third argument is a one-byte flag here
void sub_0000000140160200();   // 0x0000000140160200
void sub_0000000140160F80();   // 0x0000000140160F80
float sub_000000014015EE90();   // 0x000000014015EE90
void* sub_0000000140065B10();   // 0x0000000140065B10
void sub_000000014015EF90();   // 0x000000014015EF90

struct Binding_0000000140160E40
{
    void* pSource;
    unsigned char aBuffer[0x10];
};

struct UI
{
    char aUnknown000[0xB9];
    bool bB9;                               // 0xB9
};

extern char g_00000001419E9D30[192];   // 0x00000001419E9D30
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern bool g_0000000141EDADCF;   // 0x0000000141EDADCF
extern bool g_0000000141EDADCC;   // 0x0000000141EDADCC
extern int g_00000001419E95C0;   // 0x00000001419E95C0
extern float g_00000001419E95C8;   // 0x00000001419E95C8
extern void* g_00000001419E95E0;   // 0x00000001419E95E0
extern int g_00000001419E95E8;   // 0x00000001419E95E8
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern float g_0000000141EDE590;   // 0x0000000141EDE590
extern bool g_0000000141EDADDC;   // 0x0000000141EDADDC
extern float g_0000000141EDADD8;   // 0x0000000141EDADD8
extern void* g_0000000141F26598;   // 0x0000000141F26598
extern void* g_0000000141F2E688;   // 0x0000000141F2E688
extern POINT g_0000000141F2E690;   // 0x0000000141F2E690
extern void* g_0000000141EDADD0;   // 0x0000000141EDADD0

// 0x0000000140160E40
void sub_0000000140160E40()
{
    Binding_0000000140160E40* aBindings = (Binding_0000000140160E40*)g_00000001419E9D30;
    for (int i = 0; i < 8; ++i)
        sub_0000000140663BF0(aBindings[i].aBuffer, aBindings[i].pSource, true);
    sub_0000000140160200();

    g_0000000141EDADCF = false;
    g_0000000141EDADCC = !g_0000000141EBE4B7;
    if (g_00000001419E95C0 != 5 && g_00000001419E95C0 != 6)
    {
        g_00000001419E95C8 = 0.0f;
        g_00000001419E95C0 = g_0000000141EBE4B7 ? 7 : 0;
    }
    sub_0000000140160F80();
    g_00000001419E95E0 = nullptr;
    g_00000001419E95E8 = 0;
    UI* pUI = g_0000000141EF6910;
    if (pUI)
        g_0000000141EDADDC = pUI->bB9;
    else
        g_0000000141EDADDC = g_0000000141EDE590 > 0.0f;
    g_0000000141EDADD8 = sub_000000014015EE90();

    HWND hWnd = (HWND)g_0000000141F26598;
    POINT tCursor;
    GetCursorPos(&tCursor);
    ScreenToClient(hWnd, &tCursor);
    g_0000000141F2E690 = tCursor;
    g_0000000141F2E688 = hWnd;
    g_0000000141EDADD0 = sub_0000000140065B10();
    sub_000000014015EF90();
}
