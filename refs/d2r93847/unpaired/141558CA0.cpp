// Passes the value on to 0x1408761A0 unless the gamepad UI is on (0x140077D80) with more than one entry (+0x558).
// Written from the disassembly.

struct sub_0000000141558CA0_Widget
{
    char _unk0x000[0x558];
    unsigned int n558;                               // +0x558
};

bool sub_0000000140077D80();   // 0x0000000140077D80
void sub_00000001408761A0(void* pWidget, int nValue);   // 0x00000001408761A0

// 0x0000000141558CA0
void sub_0000000141558CA0(sub_0000000141558CA0_Widget* pWidget, int nValue)
{
    if (!sub_0000000140077D80() || pWidget->n558 <= 1)
    {
        sub_00000001408761A0(pWidget, nValue);
    }
}
