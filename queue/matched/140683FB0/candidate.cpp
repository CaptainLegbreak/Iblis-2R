struct HWND__;
struct HIMC__;
// The two import slots are named from their arguments: 0x15 and 4 are NI_COMPOSITIONSTR and CPS_CANCEL, and the
// second call takes the main window and a null context, then the "input method on" flag is cleared.
extern "C" __declspec(dllimport) int __stdcall ImmNotifyIME(HIMC__* hIMC, unsigned long dwAction, unsigned long dwIndex, unsigned long dwValue);
extern "C" __declspec(dllimport) HIMC__* __stdcall ImmAssociateContext(HWND__* hWnd, HIMC__* hIMC);

extern HWND__* g_0000000141F26598;   // 0x0000000141F26598
extern HIMC__* g_0000000141F2E788;      // 0x0000000141F2E788
extern bool g_0000000141F2E67F;         // 0x0000000141F2E67F

struct Panel_140683FB0;
void sub_000000014067FCD0(void* pChild);   // 0x000000014067FCD0
void sub_0000000140686CC0(char* pThis, int nFlags);   // 0x0000000140686CC0
void sub_0000000140685100(char* pThis, char* pData, bool bForce);   // 0x0000000140685100

struct Panel_140683FB0
{
    char aPad000[0xA21];
    bool bA21;                          // 0xA21
    bool bA22;                          // 0xA22
    bool bA23;                          // 0xA23
    char aPadA24[0xA44 - 0xA24];
    char szA44[0xC44 - 0xA44];          // 0xA44
    char szC44[0xE44 - 0xC44];          // 0xC44
    char szE44[0xF43 - 0xE44];          // 0xE44
    char szF43[0x1042 - 0xF43];         // 0xF43
    char sz1042[0x1244 - 0x1042];       // 0x1042
    int n1244;                          // 0x1244
    char aPad1248[0x1280 - 0x1248];
    void* pChild;                       // 0x1280
};

// Clears the panel's text input, closes any open composition and turns the input method off.
// 0x0000000140683FB0
void sub_0000000140683FB0(Panel_140683FB0* pThis)
{
    pThis->n1244 = 0;
    pThis->szE44[0] = 0;
    pThis->szA44[0] = 0;
    pThis->szC44[0] = 0;
    pThis->sz1042[0] = 0;
    if (pThis->pChild)
        sub_000000014067FCD0(pThis->pChild);
    pThis->bA22 = false;
    if (pThis->bA23)
    {
        pThis->bA21 = false;
        sub_0000000140686CC0(reinterpret_cast<char*>(pThis), 0);
        sub_0000000140685100(reinterpret_cast<char*>(pThis), pThis->szF43, true);
    }
    if (g_0000000141F2E67F)
    {
        ImmNotifyIME(g_0000000141F2E788, 0x15, 4, 0);   // NI_COMPOSITIONSTR, CPS_CANCEL
        if (g_0000000141F2E67F)
        {
            ImmAssociateContext(static_cast<HWND__*>((void*)g_0000000141F26598), nullptr);
            g_0000000141F2E67F = false;
        }
    }
}
