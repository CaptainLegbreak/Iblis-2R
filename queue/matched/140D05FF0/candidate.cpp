extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct Slot_00000001415B0A60
{
    char aData[0x1C8];
};

struct Owner_14065D120;
struct IObject_14065D120;
void sub_000000014065D120(Owner_14065D120* pThis, IObject_14065D120* pObject);   // 0x000000014065D120
struct Panel_140CF9C10;
void sub_0000000140CF9C10(Panel_140CF9C10* pPanel);   // 0x0000000140CF9C10

struct UI
{
    unsigned char reserved[0xD0];
    Owner_14065D120* group;   // 0xD0
};

void sub_00000001401619A0();   // 0x00000001401619A0
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415B0A60();   // 0x00000001415B0A60

extern Slot_00000001415B0A60 g_0000000141F8A0E0[];   // 0x0000000141F8A0E0
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7

struct Initializer_0000000140D05FF0
{
    Initializer_0000000140D05FF0()
    {
        sub_00000001401619A0();
        atexit(sub_00000001415B0A60);
    }
};

struct Widget_140D05FF0
{
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
    virtual void slot4(); virtual void slot5(); virtual void slot6();
    virtual void OnClose();
    unsigned char _unk0x08[0x48];
    bool bVisible;                          // 0x50
    unsigned char _unk0x51[0x07];
    Widget_140D05FF0** ppChildren;          // 0x58
    unsigned long long nChildren;           // 0x60
    unsigned char _unk0x68[0x100];
    Panel_140CF9C10* pTooltip;              // 0x168

    void sub_0000000140D05FF0();
};

// Closing the panel: drops it from the HD UI's selection group, releases one hold on the shared slot counter,
// closes its 0x168 panel, then passes the close on to the visible children.
// 0x0000000140D05FF0
void Widget_140D05FF0::sub_0000000140D05FF0()
{
    if (g_0000000141EBE4B7)
        sub_000000014065D120(g_0000000141EF6910->group, reinterpret_cast<IObject_14065D120*>(this));
    static Initializer_0000000140D05FF0 s_tInit;
    --*(int*)g_0000000141F8A0E0;
    sub_0000000140CF9C10(pTooltip);
    Widget_140D05FF0** ppEnd = ppChildren + nChildren;
    for (Widget_140D05FF0** ppChild = ppChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->bVisible)
            (*ppChild)->OnClose();
    }
}
