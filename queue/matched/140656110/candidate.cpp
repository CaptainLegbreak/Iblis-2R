struct UI;
struct Widget {
    unsigned char reserved[81];
    bool visible;
};
extern UI* g_0000000141EF6910; // 0x141EF6910
Widget* sub_000000014068FC60(UI*, const char*); // 0x14068FC60

// 0x140656110
bool sub_0000000140656110()
{
    Widget* first = g_0000000141EF6910 ? sub_000000014068FC60(g_0000000141EF6910, "ConfirmationModal") : nullptr;
    bool shown = first && first->visible;
    Widget* second = g_0000000141EF6910 ? sub_000000014068FC60(g_0000000141EF6910, "BlockingPanel") : nullptr;
    return second && second->visible && !shown;
}
