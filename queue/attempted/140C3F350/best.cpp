#include <iso646.h>
// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_14005FAB0
{

// FNV-1a over a NUL-terminated string, continuing from the given hash.

// 0x000000014005FAB0
static __declspec(noinline) unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_000000014005FAB0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}

template<class A0, class A1> __forceinline unsigned long long Call(A0&& a0, A1&& a1)
{
    return sub_000000014005FAB0((const char*)a0, (unsigned long long)a1);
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
static __forceinline unsigned long long Ask_sub_000000014005FAB0(const char* a0, unsigned long long a1) { return (unsigned long long)::Known_14005FAB0::Call(a0, a1); }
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

__forceinline void SetPending() { UI* const p = g_0000000141E076A8; if (p) p->pending = true; }
enum KeyE : int { K0 };
__forceinline bool Move(int n) { switch (n) { case 0x25: g_0000000141DDF158 -= 16; return true; case 0x26: g_0000000141DDF15C -= 16; return true; case 0x27: g_0000000141DDF158 += 16; return true; case 0x28: g_0000000141DDF15C += 16; return true; default: return false; } }
__forceinline bool Move2(const int& n) { switch (n) { case 0x25: g_0000000141DDF158 -= 16; return true; case 0x26: g_0000000141DDF15C -= 16; return true; case 0x27: g_0000000141DDF158 += 16; return true; case 0x28: g_0000000141DDF15C += 16; return true; default: return false; } }
// 0x0000000140C3F350
void sub_0000000140C3F350(Widget* panel, WidgetEvent* event)
{
    if (event->target == Ask_sub_000000014005FAB0(g_0000000141630E01, 0xaf64044c86023084ull))
    {
        if (event->action == Ask_sub_000000014005FAB0(g_00000001416366E1, 0xaf64064c860233eaull))
        {
            UI* ui = g_0000000141E076A8;
            if (!ui or !ui->pending)
            {
                KeyPayload tKey = *event->data; switch ((unsigned int)(tKey.nKey)) { case unsigned int(37): g_0000000141DDF158 -= 16; break; case unsigned int(38): g_0000000141DDF15C -= 16; break; case unsigned int(39): g_0000000141DDF158 += 16; break; case unsigned int(40): g_0000000141DDF15C += 16; break; default: goto Base; }
                SetPending();
            }
        }
    }
    else if (event->target == Ask_sub_000000014005FAB0(g_000000014162B9E9, 0xaf640e4c86024182ull)
        && event->action == Ask_sub_000000014005FAB0(g_0000000141631EB1, 0xaf640f4c86024335ull))
    {
        sub_0000000140C3F4C0(panel, true);
    }
Base:
    sub_00000001405F7FA0(panel, event);
}
