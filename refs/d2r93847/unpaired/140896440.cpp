// The byte at +0x51 of the widget's "AutoSuggestContainer" child, or 0 when there is none.

struct sub_0000000140896440_Widget
{
    char _unk0x00[0x51];
    unsigned char nValue;                            // +0x51
};

sub_0000000140896440_Widget* sub_0000000140855C90(void* pWidget, const char* szName);   // 0x0000000140855C90

// 0x0000000140896440
unsigned char sub_0000000140896440(void* pWidget)
{
    sub_0000000140896440_Widget* pChild = sub_0000000140855C90(pWidget, "AutoSuggestContainer");
    if (pChild)
    {
        return pChild->nValue;
    }

    return 0;
}
