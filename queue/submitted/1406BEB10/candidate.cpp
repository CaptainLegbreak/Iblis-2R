// Refresh by mode: after the base step, registers the mode's callback (mode 5 also registers a second one with the
// other list), runs the shared update, then the mode-5 extra step, then the widget's own refresh.
struct Widget_1406BEB10;
struct Callback {
    const void* type;
    Widget_1406BEB10* owner;
    __int64 a, b, c, d;
};
struct Widget_1406BEB10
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
extern void* g_0000000141745FC0[]; // 0x0000000141745FC0
extern void* g_0000000141745FF0[]; // 0x0000000141745FF0
extern void* g_0000000141745F90[]; // 0x0000000141745F90
extern void* g_0000000141745F30[]; // 0x0000000141745F30
extern void* g_0000000141745F00[]; // 0x0000000141745F00
extern void* g_0000000141745ED0[]; // 0x0000000141745ED0
extern void* g_0000000141745F60[]; // 0x0000000141745F60
void sub_00000001406AF260(); // 0x00000001406AF260
void sub_0000000140657D10(Widget_1406BEB10*, Callback*); // 0x0000000140657D10
// iblis: differs the widget and its callback record as this caller builds them; same pointers
void sub_0000000140657BF0(Widget_1406BEB10*, Callback*); // 0x0000000140657BF0
// iblis: differs the widget and its callback record as this caller builds them; same pointers
void* sub_00000001406ACEE0();   // 0x00000001406ACEE0
void sub_00000001406AD060(void*);   // 0x00000001406AD060
void sub_00000001406C12E0(Widget_1406BEB10*);   // 0x00000001406C12E0
// iblis: differs this caller's view of the widget; same pointer

// 0x00000001406BEB10
void sub_00000001406BEB10(Widget_1406BEB10* pWidget)
{
    sub_00000001406AF260();
    switch (pWidget->nMode)
    {
    case 0:
    {
        Callback callback;
        callback.owner = pWidget;
        callback.type = g_0000000141745FC0;
        sub_0000000140657BF0(pWidget, &callback);
        break;
    }
    case 1:
    {
        Callback callback;
        callback.owner = pWidget;
        callback.type = g_0000000141745FF0;
        sub_0000000140657BF0(pWidget, &callback);
        break;
    }
    case 2:
    {
        Callback callback;
        callback.owner = pWidget;
        callback.type = g_0000000141745F90;
        sub_0000000140657BF0(pWidget, &callback);
        break;
    }
    case 3:
    {
        Callback callback;
        callback.owner = pWidget;
        callback.type = g_0000000141745F30;
        sub_0000000140657BF0(pWidget, &callback);
        break;
    }
    case 4:
    {
        Callback callback;
        callback.owner = pWidget;
        callback.type = g_0000000141745F00;
        sub_0000000140657BF0(pWidget, &callback);
        break;
    }
    case 5:
    {
        Callback callback;
        callback.type = g_0000000141745ED0;
        callback.owner = pWidget;
        sub_0000000140657BF0(pWidget, &callback);
        callback.type = g_0000000141745F60;
        callback.owner = pWidget;
        sub_0000000140657D10(pWidget, &callback);
        break;
    }
    }
    sub_00000001406AD060(sub_00000001406ACEE0());
    if (pWidget->nMode == 5)
        sub_00000001406C12E0(pWidget);
    pWidget->Refresh();
}
