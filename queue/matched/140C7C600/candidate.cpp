extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
// Closes a panel: hides its UI widget (found by the panel's name) when that is shown, otherwise runs its own close
// step if it is open; an open panel also takes one off the open-panel count. Then 0x140C8F130.
struct Slot_00000001415222E0
{
    char aData[0x1C8];
};
void sub_0000000140135760();   // 0x0000000140135760
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415222E0();   // 0x00000001415222E0
extern Slot_00000001415222E0 g_0000000141E9ACD0[];   // 0x0000000141E9ACD0

struct Initializer_140C7C600
{
    Initializer_140C7C600()
    {
        sub_0000000140135760();
        atexit(sub_00000001415222E0);
    }
};

struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
struct Widget
{
    char pad00[0x51];
    bool visible;                            // 0x51
};
Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140
struct Object_140C4D2B0;
void sub_00000001405FECC0(Object_140C4D2B0* pObject);   // 0x00000001405FECC0

class Owner_140C8F5B0
{
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16();
    virtual void Close();                   // 0x88
    char pad008[0x1A0 - 0x08];
    const char* szName;                     // 0x1A0
    char pad1A8[0x1D8 - 0x1A8];
    bool bOpen;                             // 0x1D8
};
void sub_0000000140C8F130(Owner_140C8F5B0* pPanel);   // 0x0000000140C8F130

// 0x0000000140C7C600
void sub_0000000140C7C600(Owner_140C8F5B0* pPanel)
{
    Widget* pWidget = g_0000000141E076A8 ? sub_0000000140620140(g_0000000141E076A8, pPanel->szName) : nullptr;
    if (pWidget && pWidget->visible)
        sub_00000001405FECC0((Object_140C4D2B0*)pWidget);
    else if (pPanel->bOpen)
        pPanel->Close();
    if (pPanel->bOpen)
    {
        static Initializer_140C7C600 s_tInit;
        --*(int*)g_0000000141E9ACD0;
    }
    sub_0000000140C8F130(pPanel);
}
