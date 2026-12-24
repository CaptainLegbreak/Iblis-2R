
namespace ip0 {
// FNV-1a over a NUL-terminated string, continuing from the given hash.


__declspec(noinline) unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_00000001400649B0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}

}
namespace ip1 {
struct Widget {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void invoke(void*) = 0;
    unsigned char reserved[72];
    bool active;
    Widget** begin;
    unsigned long long count;
};



__declspec(noinline) void sub_00000001406678E0(Widget* panel, void* event)
{
    if (panel->active) {
        Widget** it = panel->begin + panel->count;
        while (it != panel->begin) {
            Widget* child = it[-1];
            --it;
            if (child->active)
                child->invoke(event);
        }
    }
}

}
// Message handler: arrow keys move the view offset by 16 (left/right on x, up/down on y) and mark the UI as pending,
// unless the UI is already pending; a resolution change refreshes the layout. Everything then goes to the base handler.
struct Widget;
struct KeyPayload { char pad[0x10]; int nKey; char pad14[0x2C]; };
struct WidgetEvent { unsigned long long target, action; KeyPayload* data; };
extern const char g_000000014171CE51[]; // 0x000000014171CE51
extern const char g_0000000141722949[]; // 0x0000000141722949
extern const char g_00000001417177B1[]; // 0x00000001417177B1
extern const char g_000000014171E039[]; // 0x000000014171E039
unsigned long long sub_00000001400649B0(const char*, unsigned long long); // 0x00000001400649B0
void sub_00000001406678E0(Widget*, void*); // 0x00000001406678E0
// iblis: differs The widget dispatcher takes both the panel and event as in the submitted 1406678E0 definition.
void sub_0000000140CBA710(void* pArg0, bool nArg); // 0x0000000140CBA710
struct UI {
    unsigned char reserved[184];
    bool pending;
};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
extern int g_0000000141ECE430; // 0x0000000141ECE430
extern int g_0000000141ECE434; // 0x0000000141ECE434

// 0x0000000140CBA590
void sub_0000000140CBA590(Widget* panel, WidgetEvent* event)
{
    if (event->target == ((decltype(&::sub_00000001400649B0))&ip0::sub_00000001400649B0)(g_000000014171CE51, 0xaf64044c86023084ull))
    {
        if (event->action == ((decltype(&::sub_00000001400649B0))&ip0::sub_00000001400649B0)(g_0000000141722949, 0xaf64064c860233eaull))
        {
            UI* ui = g_0000000141EF6910;
            if (!ui || !ui->pending)
            {
                KeyPayload tKey = *event->data;
                switch (tKey.nKey)
                {
                case 0x25:
                    g_0000000141ECE430 -= 16;
                    break;
                case 0x26:
                    g_0000000141ECE434 -= 16;
                    break;
                case 0x27:
                    g_0000000141ECE430 += 16;
                    break;
                case 0x28:
                    g_0000000141ECE434 += 16;
                    break;
                default:
                    goto Base;
                }
                if (ui)
                    ui->pending = true;
            }
        }
    }
    else if (event->target == ((decltype(&::sub_00000001400649B0))&ip0::sub_00000001400649B0)(g_00000001417177B1, 0xaf640e4c86024182ull)
        && event->action == ((decltype(&::sub_00000001400649B0))&ip0::sub_00000001400649B0)(g_000000014171E039, 0xaf640f4c86024335ull))
    {
        sub_0000000140CBA710(panel, true);
    }
Base:
    ((decltype(&::sub_00000001406678E0))&ip1::sub_00000001406678E0)(panel, event);
}
