struct Widget;
struct Owner_140CC45B0
{
    unsigned char pad000[0x598];
    void* pView;   // 0x598
};
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
Widget* sub_000000014018B0C0(); // 0x14018B0C0
struct Handler_140670F90;
void sub_0000000140670F90(Handler_140670F90* pThis, int nValue);   // 0x0000000140670F90
struct Handler_1406710E0;
void sub_00000001406710E0(Handler_1406710E0* pThis, int nValue);   // 0x00000001406710E0
struct Owner_67FF80;
void sub_000000014067FF80(Owner_67FF80* owner);   // 0x000000014067FF80

// Refreshes the owner's view, then (when the flag is set) resets states 0, 2 and 1 and slots 12 and 13 of the panel widget.
// 0x0000000140CC45B0
void sub_0000000140CC45B0(Owner_140CC45B0* pOwner)
{
    if (pOwner->pView)
        sub_000000014067FF80((Owner_67FF80*)pOwner->pView);
    if (g_0000000141EBE4B7)
    {
        Widget* panel = sub_000000014018B0C0();
        if (panel)
        {
            Widget* widget = *(Widget**)((char*)panel + 0x440);
            if (widget)
            {
                sub_0000000140670F90((Handler_140670F90*)widget, 0);
                sub_0000000140670F90((Handler_140670F90*)widget, 2);
                sub_0000000140670F90((Handler_140670F90*)widget, 1);
                sub_00000001406710E0((Handler_1406710E0*)widget, 12);
                sub_00000001406710E0((Handler_1406710E0*)widget, 13);
            }
        }
    }
}
