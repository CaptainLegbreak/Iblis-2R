struct Widget;
struct Owner_67FF80;
void sub_00000001406105E0(Owner_67FF80* owner);   // 0x00000001406105E0
Widget* sub_0000000140156960();   // 0x0000000140156960
struct Handler_1406016E0;
void sub_00000001406016E0(Handler_1406016E0* pThis, int nValue);   // 0x00000001406016E0
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
struct Owner140C800D0
{
    char _unk0x00[0x308];
    int nState;
    char _unk0x30C[0x28C];
    void* pChild;
};
struct Screen140C800D0
{
    char _unk0x00[0x440];
    Widget* pWidget;
};

// Refreshes the child, then (when enabled) sets the screen widget to state 2 and then to the owner's state.
// 0x0000000140C800D0
void sub_0000000140C800D0(Owner140C800D0* pOwner)
{
    if (pOwner->pChild)
    {
        sub_00000001406105E0((Owner_67FF80*)pOwner->pChild);
    }
    if (g_0000000141DCF25F)
    {
        Screen140C800D0* pScreen = (Screen140C800D0*)sub_0000000140156960();
        if (pScreen)
        {
            Widget* pWidget = pScreen->pWidget;
            if (pWidget)
            {
                sub_00000001406016E0((Handler_1406016E0*)pWidget, 2);
                sub_00000001406016E0((Handler_1406016E0*)pWidget, pOwner->nState);
            }
        }
    }
}
