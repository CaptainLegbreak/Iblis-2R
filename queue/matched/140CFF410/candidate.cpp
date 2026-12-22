extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
// Closes a panel: hides its UI widget (found by the panel's name) when that is shown, otherwise runs its own close
// step if it is open; an open panel also takes one off the open-panel count. Then 0x140D11B70.
struct Slot_00000001415B0A60
{
    char aData[0x1C8];
};
void sub_00000001401619A0();   // 0x00000001401619A0
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415B0A60();   // 0x00000001415B0A60
extern Slot_00000001415B0A60 g_0000000141F8A0E0[];   // 0x0000000141F8A0E0

struct Initializer_140CFF410
{
    Initializer_140CFF410()
    {
        sub_00000001401619A0();
        atexit(sub_00000001415B0A60);
    }
};

struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
struct Widget
{
    char pad00[0x51];
    bool visible;                            // 0x51
};
Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60
struct Object_140CC84C0;
void sub_000000014066E600(Object_140CC84C0* pObject);   // 0x000000014066E600

class Panel_140D11B70
{
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16();
    virtual void Close();                   // 0x88
    char pad008[0x1A8 - 0x08];
    const char* szName;                     // 0x1A8
    char pad1B0[0x1E0 - 0x1B0];
    bool bOpen;                             // 0x1E0
};
void sub_0000000140D11B70(Panel_140D11B70* pPanel);   // 0x0000000140D11B70

// 0x0000000140CFF410
void sub_0000000140CFF410(Panel_140D11B70* pPanel)
{
    Widget* pWidget = g_0000000141EF6910 ? sub_000000014068FC60(g_0000000141EF6910, pPanel->szName) : nullptr;
    if (pWidget && pWidget->visible)
        sub_000000014066E600((Object_140CC84C0*)pWidget);
    else if (pPanel->bOpen)
        pPanel->Close();
    if (pPanel->bOpen)
    {
        static Initializer_140CFF410 s_tInit;
        --*(int*)g_0000000141F8A0E0;
    }
    sub_0000000140D11B70(pPanel);
}
