struct Widget;
struct Callback {
    const void* type;
    Widget* owner;
    __int64 a, b, c, d;
};
extern void* g_000000014173D3F0[]; // 0x14173D3F0
extern void* g_000000014173D678[]; // 0x14173D678
void sub_00000001406AF260(); // 0x1406AF260
void sub_0000000140657D10(Widget*, Callback*); // 0x140657D10
void sub_0000000140657BF0(Widget*, Callback*); // 0x140657BF0

// 0x140658890
void sub_0000000140658890(Widget* widget)
{
    sub_00000001406AF260();
    Callback callback;
    callback.type = g_000000014173D3F0;
    callback.owner = widget;
    sub_0000000140657D10(widget, &callback);
    callback.type = g_000000014173D678;
    callback.owner = widget;
    sub_0000000140657BF0(widget, &callback);
}
