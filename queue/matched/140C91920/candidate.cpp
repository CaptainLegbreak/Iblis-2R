struct Widget
{
    char unk0x000[0x440];
    Widget* pTarget0x440;
};

extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
Widget* sub_0000000140156960();   // 0x0000000140156960
struct Handler_1406016E0;
void sub_00000001406016E0(Handler_1406016E0* pThis, int nValue);   // 0x00000001406016E0

// 0x0000000140C91920
void sub_0000000140C91920()
{
    if (g_0000000141DCF25F)
    {
        Widget* pWidget = sub_0000000140156960();
        if (pWidget && pWidget->pTarget0x440)
        {
            sub_00000001406016E0((Handler_1406016E0*)pWidget->pTarget0x440, 0);
        }
    }
}
