
// 0x1400649B0's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_1400649B0 { namespace {
// FNV-1a over a NUL-terminated string, continuing from the given hash.

// 0x00000001400649B0
__declspec(noinline) unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_00000001400649B0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
} }
struct Widget;
struct HWND__;
struct WidgetEvent140D55350
{
    unsigned long long id;      // 0x00
    unsigned long long subId;   // 0x08
    const char* pText;          // 0x10
    bool bShowText;             // 0x18
};
extern const char g_0000000141741361[];   // 0x0000000141741361
extern const char g_000000014171EA39[];   // 0x000000014171EA39
extern void* g_0000000141F26598;   // 0x0000000141F26598
// iblis: differs the same global, seen through the types this unit names
extern "C" __declspec(dllimport) int __stdcall ShowWindow(HWND__* hWnd, int nCmdShow);
__forceinline unsigned long long call_1400649B0(const char* a0, unsigned long long a1) { return (unsigned long long)callee_1400649B0::sub_00000001400649B0(a0, a1); }
void sub_0000000140BBA110(void* pUnused, const char* pText);   // 0x0000000140BBA110
void sub_0000000140675550(Widget* panel, WidgetEvent140D55350* event);   // 0x0000000140675550

// On the modal-message "confirm" event, reports the event's text (only when it asks for it) and minimizes the game
// window; other events go to 0x140675550.
// 0x0000000140D55350
void sub_0000000140D55350(Widget* panel, WidgetEvent140D55350* event)
{
    if (event->id == call_1400649B0(g_0000000141741361, 0xAF64004C860229B8ull)
        && event->subId == call_1400649B0(g_000000014171EA39, 0xAF63FE4C86022652ull))
    {
        sub_0000000140BBA110(panel, event->pText && event->bShowText ? event->pText : nullptr);
        ShowWindow((HWND__*)g_0000000141F26598, 6);
        return;
    }
    sub_0000000140675550(panel, event);
}
