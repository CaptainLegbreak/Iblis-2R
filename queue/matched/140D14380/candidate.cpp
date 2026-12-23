struct Widget
{
    char unk0x000[0x440];
    Widget* pTarget0x440;
};

extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
Widget* sub_000000014018B0C0();   // 0x000000014018B0C0
struct Handler_140670F90;
void sub_0000000140670F90(Handler_140670F90* pThis, int nValue);   // 0x0000000140670F90

// 0x0000000140D14380
void sub_0000000140D14380()
{
    if (g_0000000141EBE4B7)
    {
        Widget* pWidget = sub_000000014018B0C0();
        if (pWidget && pWidget->pTarget0x440)
        {
            sub_0000000140670F90((Handler_140670F90*)pWidget->pTarget0x440, 0);
        }
    }
}
