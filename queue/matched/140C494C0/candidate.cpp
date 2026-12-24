struct Widget;
struct Owner_140C494C0
{
    unsigned char pad000[0x598];
    void* pView;   // 0x598
};
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
Widget* sub_0000000140156960(); // 0x140156960
struct Handler_1406016E0;
void sub_00000001406016E0(Handler_1406016E0* pThis, int nValue);   // 0x00000001406016E0
struct Handler_140601830;
void sub_0000000140601830(Handler_140601830* pThis, int nValue);   // 0x0000000140601830
struct Owner_67FF80;
void sub_00000001406105E0(Owner_67FF80* owner);   // 0x00000001406105E0

// Refreshes the owner's view, then (when the flag is set) resets states 0, 2 and 1 and slots 12 and 13 of the panel widget.
// 0x0000000140C494C0
void sub_0000000140C494C0(Owner_140C494C0* pOwner)
{
    if (pOwner->pView)
        sub_00000001406105E0((Owner_67FF80*)pOwner->pView);
    if (g_0000000141DCF25F)
    {
        Widget* panel = sub_0000000140156960();
        if (panel)
        {
            Widget* widget = *(Widget**)((char*)panel + 0x440);
            if (widget)
            {
                sub_00000001406016E0((Handler_1406016E0*)widget, 0);
                sub_00000001406016E0((Handler_1406016E0*)widget, 2);
                sub_00000001406016E0((Handler_1406016E0*)widget, 1);
                sub_0000000140601830((Handler_140601830*)widget, 12);
                sub_0000000140601830((Handler_140601830*)widget, 13);
            }
        }
    }
}
