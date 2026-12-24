
namespace ip0 {
// FNV-1a over a NUL-terminated string, continuing from the given hash.


__declspec(noinline) unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_000000014005FAB0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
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



__declspec(noinline) void sub_00000001405F7FA0(Widget* panel, void* event)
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
extern const char g_0000000141630E01[]; // 0x0000000141630E01
extern const char g_00000001416366E1[]; // 0x00000001416366E1
extern const char g_000000014162B9E9[]; // 0x000000014162B9E9
extern const char g_0000000141631EB1[]; // 0x0000000141631EB1
unsigned long long sub_000000014005FAB0(const char*, unsigned long long); // 0x000000014005FAB0
void sub_00000001405F7FA0(Widget*, void*); // 0x00000001405F7FA0
// iblis: differs The widget dispatcher takes both the panel and event as in the submitted 1405F7FA0 definition.
void sub_0000000140C3F4C0(void* pArg0, bool nArg); // 0x0000000140C3F4C0
struct UI {
    unsigned char reserved[184];
    bool pending;
};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
extern int g_0000000141DDF158; // 0x0000000141DDF158
extern int g_0000000141DDF15C; // 0x0000000141DDF15C

// 0x0000000140C3F350
void sub_0000000140C3F350(Widget* panel, WidgetEvent* event)
{
    if (event->target == ((decltype(&::sub_000000014005FAB0))&ip0::sub_000000014005FAB0)(g_0000000141630E01, 0xaf64044c86023084ull))
    {
        if (event->action == ((decltype(&::sub_000000014005FAB0))&ip0::sub_000000014005FAB0)(g_00000001416366E1, 0xaf64064c860233eaull))
        {
            UI* ui = g_0000000141E076A8;
            if (!ui || !ui->pending)
            {
                KeyPayload tKey = *event->data;
                switch (tKey.nKey)
                {
                case 0x25:
                    g_0000000141DDF158 -= 16;
                    break;
                case 0x26:
                    g_0000000141DDF15C -= 16;
                    break;
                case 0x27:
                    g_0000000141DDF158 += 16;
                    break;
                case 0x28:
                    g_0000000141DDF15C += 16;
                    break;
                default:
                    goto Base;
                }
                if (ui)
                    ui->pending = true;
            }
        }
    }
    else if (event->target == ((decltype(&::sub_000000014005FAB0))&ip0::sub_000000014005FAB0)(g_000000014162B9E9, 0xaf640e4c86024182ull)
        && event->action == ((decltype(&::sub_000000014005FAB0))&ip0::sub_000000014005FAB0)(g_0000000141631EB1, 0xaf640f4c86024335ull))
    {
        sub_0000000140C3F4C0(panel, true);
    }
Base:
    ((decltype(&::sub_00000001405F7FA0))&ip1::sub_00000001405F7FA0)(panel, event);
}
