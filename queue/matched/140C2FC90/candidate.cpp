struct Widget;
struct WidgetEvent1405F7FA0
{
    unsigned long long id;
    unsigned long long subId;
};
extern const char g_000000014162D861[];   // 0x000000014162D861
extern const char g_0000000141630E01[];   // 0x0000000141630E01
unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
void sub_00000001405F7FA0(Widget* panel, void* event);   // 0x00000001405F7FA0
void sub_0000000140C33060(Widget* panel, WidgetEvent1405F7FA0* event);   // 0x0000000140C33060
void sub_0000000140C2FD20(Widget* panel, WidgetEvent1405F7FA0* event);   // 0x0000000140C2FD20

// Handles the party panel message, then the input message; anything else goes to the base handler.
// 0x0000000140C2FC90
void sub_0000000140C2FC90(Widget* panel, WidgetEvent1405F7FA0* event)
{
    unsigned long long nParty = sub_000000014005FAB0(g_000000014162D861, 0xAF640D4C86023FCFull);
    unsigned long long nId = event->id;
    if (nId == nParty)
    {
        sub_0000000140C33060(panel, event);
        nId = event->id;
    }
    if (nId == sub_000000014005FAB0(g_0000000141630E01, 0xAF64044C86023084ull))
        sub_0000000140C2FD20(panel, event);
    else
        sub_00000001405F7FA0(panel, event);
}
