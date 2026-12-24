// Refresh by mode: after the base step, registers the mode's callback (mode 5 also registers a second one with the
// other list), runs the shared update, then the mode-5 extra step, then the widget's own refresh.
struct Widget_14064F360;
struct Callback {
    const void* type;
    Widget_14064F360* owner;
    __int64 a, b, c, d;
};
struct Widget_14064F360
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22();
    virtual void Refresh();                 // +0xB8
    char pad008[0x200 - 0x8];
    int nMode;                              // 0x200
};
extern void* g_00000001416593E8[]; // 0x00000001416593E8
extern void* g_0000000141659418[]; // 0x0000000141659418
extern void* g_00000001416593B8[]; // 0x00000001416593B8
extern void* g_0000000141659328[]; // 0x0000000141659328
extern void* g_0000000141659358[]; // 0x0000000141659358
extern void* g_00000001416592F8[]; // 0x00000001416592F8
extern void* g_0000000141659388[]; // 0x0000000141659388
void sub_000000014063FA60(); // 0x000000014063FA60
void sub_00000001405E83D0(Widget_14064F360*, Callback*); // 0x00000001405E83D0
// iblis: differs the widget and its callback record as this caller builds them; same pointers
void sub_00000001405E82B0(Widget_14064F360*, Callback*); // 0x00000001405E82B0
// iblis: differs the widget and its callback record as this caller builds them; same pointers
void* sub_000000014063D720();   // 0x000000014063D720
void sub_000000014063D8A0(void*);   // 0x000000014063D8A0
void sub_00000001406519A0(Widget_14064F360*);   // 0x00000001406519A0
// iblis: differs this caller's view of the widget; same pointer

// 0x000000014064F360
void sub_000000014064F360(Widget_14064F360* pWidget)
{
    sub_000000014063FA60();
    switch (pWidget->nMode)
    {
    case 0:
    {
        Callback callback;
        callback.owner = pWidget;
        callback.type = g_00000001416593E8;
        sub_00000001405E82B0(pWidget, &callback);
        break;
    }
    case 1:
    {
        Callback callback;
        callback.owner = pWidget;
        callback.type = g_0000000141659418;
        sub_00000001405E82B0(pWidget, &callback);
        break;
    }
    case 2:
    {
        Callback callback;
        callback.owner = pWidget;
        callback.type = g_00000001416593B8;
        sub_00000001405E82B0(pWidget, &callback);
        break;
    }
    case 3:
    {
        Callback callback;
        callback.owner = pWidget;
        callback.type = g_0000000141659328;
        sub_00000001405E82B0(pWidget, &callback);
        break;
    }
    case 4:
    {
        Callback callback;
        callback.owner = pWidget;
        callback.type = g_0000000141659358;
        sub_00000001405E82B0(pWidget, &callback);
        break;
    }
    case 5:
    {
        Callback callback;
        callback.type = g_00000001416592F8;
        callback.owner = pWidget;
        sub_00000001405E82B0(pWidget, &callback);
        callback.type = g_0000000141659388;
        callback.owner = pWidget;
        sub_00000001405E83D0(pWidget, &callback);
        break;
    }
    }
    sub_000000014063D8A0(sub_000000014063D720());
    if (pWidget->nMode == 5)
        sub_00000001406519A0(pWidget);
    pWidget->Refresh();
}
