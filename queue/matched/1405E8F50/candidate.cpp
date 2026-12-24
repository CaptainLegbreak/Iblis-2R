struct Widget;
struct Callback {
    const void* type;
    Widget* owner;
    __int64 a, b, c, d;
};
extern void* g_00000001416503C0[]; // 0x1416503C0
extern void* g_0000000141650648[]; // 0x141650648
void sub_000000014063FA60(); // 0x14063FA60
struct Owner_1405E83D0;
struct Slot_1405E83D0;
void sub_00000001405E83D0(Owner_1405E83D0* pThis, Slot_1405E83D0* pFrom);   // 0x00000001405E83D0
struct Owner_1405E82B0;
struct Erased_1405E82B0;
void sub_00000001405E82B0(Owner_1405E82B0* pOwner, Erased_1405E82B0* pNew);   // 0x00000001405E82B0

// 0x1405E8F50
void sub_00000001405E8F50(Widget* widget)
{
    sub_000000014063FA60();
    Callback callback;
    callback.type = g_00000001416503C0;
    callback.owner = widget;
    sub_00000001405E83D0((Owner_1405E83D0*)widget, (Slot_1405E83D0*)&callback);
    callback.type = g_0000000141650648;
    callback.owner = widget;
    sub_00000001405E82B0((Owner_1405E82B0*)widget, (Erased_1405E82B0*)&callback);
}
