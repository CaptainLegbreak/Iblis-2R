extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct Slot_00000001415222E0
{
    char aData[0x1C8];
};

struct Owner_1405FED20;
struct IObject_1405FED20;
void sub_00000001405FED20(Owner_1405FED20* pThis, IObject_1405FED20* pObject);   // 0x00000001405FED20
struct Panel_140C76E60;
void sub_0000000140C76E60(Panel_140C76E60* pPanel);   // 0x0000000140C76E60

struct UI
{
    unsigned char reserved[0xD0];
    Owner_1405FED20* group;   // 0xD0
};

void sub_0000000140135760();   // 0x0000000140135760
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415222E0();   // 0x00000001415222E0

extern Slot_00000001415222E0 g_0000000141E9ACD0[];   // 0x0000000141E9ACD0
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F

struct Initializer_0000000140C83C60
{
    Initializer_0000000140C83C60()
    {
        sub_0000000140135760();
        atexit(sub_00000001415222E0);
    }
};

struct Widget_140C83C60
{
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
    virtual void slot4(); virtual void slot5(); virtual void slot6();
    virtual void OnClose();
    unsigned char _unk0x08[0x48];
    bool bVisible;                          // 0x50
    unsigned char _unk0x51[0x07];
    Widget_140C83C60** ppChildren;          // 0x58
    unsigned long long nChildren;           // 0x60
    unsigned char _unk0x68[0x100];
    Panel_140C76E60* pTooltip;              // 0x168

    void sub_0000000140C83C60();
};

// Closing the panel: drops it from the HD UI's selection group, releases one hold on the shared slot counter,
// closes its 0x168 panel, then passes the close on to the visible children.
// 0x0000000140C83C60
void Widget_140C83C60::sub_0000000140C83C60()
{
    if (g_0000000141DCF25F)
        sub_00000001405FED20(g_0000000141E076A8->group, reinterpret_cast<IObject_1405FED20*>(this));
    static Initializer_0000000140C83C60 s_tInit;
    --*(int*)g_0000000141E9ACD0;
    sub_0000000140C76E60(pTooltip);
    Widget_140C83C60** ppEnd = ppChildren + nChildren;
    for (Widget_140C83C60** ppChild = ppChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->bVisible)
            (*ppChild)->OnClose();
    }
}
