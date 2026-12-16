struct Widget;
struct WidgetEvent1406678E0
{
    unsigned long long id;
    unsigned long long subId;
};
extern const char g_00000001417197A1[];   // 0x00000001417197A1
extern const char g_000000014171CE51[];   // 0x000000014171CE51
unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
void sub_00000001406678E0(Widget* panel, void* event);   // 0x00000001406678E0
void sub_0000000140CAF550(Widget* panel, WidgetEvent1406678E0* event);   // 0x0000000140CAF550
void sub_0000000140CABD70(Widget* panel, WidgetEvent1406678E0* event);   // 0x0000000140CABD70

// Handles the party panel message, then the input message; anything else goes to the base handler.
// 0x0000000140CABCE0
void sub_0000000140CABCE0(Widget* panel, WidgetEvent1406678E0* event)
{
    unsigned long long nParty = sub_00000001400649B0(g_00000001417197A1, 0xAF640D4C86023FCFull);
    unsigned long long nId = event->id;
    if (nId == nParty)
    {
        sub_0000000140CAF550(panel, event);
        nId = event->id;
    }
    if (nId == sub_00000001400649B0(g_000000014171CE51, 0xAF64044C86023084ull))
        sub_0000000140CABD70(panel, event);
    else
        sub_00000001406678E0(panel, event);
}
