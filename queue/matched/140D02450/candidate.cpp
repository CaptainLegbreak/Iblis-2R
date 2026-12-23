struct Widget;
struct Owner_67FF80;
void sub_000000014067FF80(Owner_67FF80* owner);   // 0x000000014067FF80
Widget* sub_000000014018B0C0();   // 0x000000014018B0C0
struct Handler_140670F90;
void sub_0000000140670F90(Handler_140670F90* pThis, int nValue);   // 0x0000000140670F90
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
struct Owner140D02450
{
    char _unk0x00[0x308];
    int nState;
    char _unk0x30C[0x28C];
    void* pChild;
};
struct Screen140D02450
{
    char _unk0x00[0x440];
    Widget* pWidget;
};

// Refreshes the child, then (when enabled) sets the screen widget to state 2 and then to the owner's state.
// 0x0000000140D02450
void sub_0000000140D02450(Owner140D02450* pOwner)
{
    if (pOwner->pChild)
    {
        sub_000000014067FF80((Owner_67FF80*)pOwner->pChild);
    }
    if (g_0000000141EBE4B7)
    {
        Screen140D02450* pScreen = (Screen140D02450*)sub_000000014018B0C0();
        if (pScreen)
        {
            Widget* pWidget = pScreen->pWidget;
            if (pWidget)
            {
                sub_0000000140670F90((Handler_140670F90*)pWidget, 2);
                sub_0000000140670F90((Handler_140670F90*)pWidget, pOwner->nState);
            }
        }
    }
}
