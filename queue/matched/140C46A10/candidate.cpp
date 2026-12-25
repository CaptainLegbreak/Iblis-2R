extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct Slot_00000001415222E0
{
    char aData[0x1C8];
};

struct IObject_1405FED20;
void sub_00000001405FED20(IObject_1405FED20* pObject);   // 0x00000001405FED20
struct Table_1670A0;
void sub_0000000140138BC0(Table_1670A0* p, unsigned long long key);   // 0x0000000140138BC0
extern void* g_0000000141E076B0;   // 0x0000000141E076B0

void sub_0000000140135760();   // 0x0000000140135760
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415222E0();   // 0x00000001415222E0

extern Slot_00000001415222E0 g_0000000141E9ACD0[];   // 0x0000000141E9ACD0
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F

struct Initializer_0000000140C46A10
{
    Initializer_0000000140C46A10()
    {
        sub_0000000140135760();
        atexit(sub_00000001415222E0);
    }
};

struct Widget_140C46A10
{
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
    virtual void slot4(); virtual void slot5(); virtual void slot6();
    virtual void OnClose();
    unsigned char _unk0x08[0x48];
    bool bVisible;                          // 0x50
    unsigned char _unk0x51[0x07];
    Widget_140C46A10** ppChildren;          // 0x58
    unsigned long long nChildren;           // 0x60

    void sub_0000000140C46A10();
};

// Closing the panel: clears its entry in the HD UI's table, drops it from the selection group, releases one hold on the shared
// slot counter, then passes the close on to the visible children.
// 0x0000000140C46A10
void Widget_140C46A10::sub_0000000140C46A10()
{
    sub_0000000140138BC0(reinterpret_cast<Table_1670A0*>(g_0000000141E076B0), 0x7D8F57E3857C067Dull);
    if (g_0000000141DCF25F)
        sub_00000001405FED20(reinterpret_cast<IObject_1405FED20*>(this));
    static Initializer_0000000140C46A10 s_tInit;
    --*(int*)g_0000000141E9ACD0;
    Widget_140C46A10** ppEnd = ppChildren + nChildren;
    for (Widget_140C46A10** ppChild = ppChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->bVisible)
            (*ppChild)->OnClose();
    }
}
