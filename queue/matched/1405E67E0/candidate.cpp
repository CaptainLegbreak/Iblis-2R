struct UI;
struct Widget {
    unsigned char reserved[81];
    bool visible;
};
extern UI* g_0000000141E076A8; // 0x141E076A8
Widget* sub_0000000140620140(UI*, const char*); // 0x140620140

// 0x1405E67E0
bool sub_00000001405E67E0()
{
    Widget* first = g_0000000141E076A8 ? sub_0000000140620140(g_0000000141E076A8, "ConfirmationModal") : nullptr;
    bool shown = first && first->visible;
    Widget* second = g_0000000141E076A8 ? sub_0000000140620140(g_0000000141E076A8, "BlockingPanel") : nullptr;
    return second && second->visible && !shown;
}
