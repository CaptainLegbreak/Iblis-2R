
// 0x14005FAB0's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_14005FAB0 { namespace {
// FNV-1a over a NUL-terminated string, continuing from the given hash.

// 0x000000014005FAB0
__declspec(noinline) unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_000000014005FAB0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
} }
struct Widget;
struct HWND__;
struct WidgetEvent140CD10F0
{
    unsigned long long id;      // 0x00
    unsigned long long subId;   // 0x08
    const char* pText;          // 0x10
    bool bShowText;             // 0x18
};
extern const char g_00000001416546D9[];   // 0x00000001416546D9
extern const char g_00000001416327F1[];   // 0x00000001416327F1
extern HWND__* g_0000000141E37328;   // 0x0000000141E37328
extern "C" __declspec(dllimport) int __stdcall ShowWindow(HWND__* hWnd, int nCmdShow);
__forceinline unsigned long long call_14005FAB0(const char* a0, unsigned long long a1) { return (unsigned long long)callee_14005FAB0::sub_000000014005FAB0(a0, a1); }
void sub_0000000140B40060(void* pUnused, const char* pText);   // 0x0000000140B40060
void sub_0000000140605CA0(Widget* panel, WidgetEvent140CD10F0* event);   // 0x0000000140605CA0

// On the modal-message "confirm" event, reports the event's text (only when it asks for it) and minimizes the game
// window; other events go to 0x140605CA0.
// 0x0000000140CD10F0
void sub_0000000140CD10F0(Widget* panel, WidgetEvent140CD10F0* event)
{
    if (event->id == call_14005FAB0(g_00000001416546D9, 0xAF64004C860229B8ull)
        && event->subId == call_14005FAB0(g_00000001416327F1, 0xAF63FE4C86022652ull))
    {
        sub_0000000140B40060(panel, event->pText && event->bShowText ? event->pText : nullptr);
        ShowWindow(g_0000000141E37328, 6);
        return;
    }
    sub_0000000140605CA0(panel, event);
}
