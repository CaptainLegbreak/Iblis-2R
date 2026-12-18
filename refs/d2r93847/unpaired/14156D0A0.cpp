// Passes the value on to 0x1408761A0 unless the gamepad UI is on (0x140077D80) and the flag at +0x13FC is set.
// Written from the disassembly.

struct sub_000000014156D0A0_Widget
{
    char _unk0x0000[0x13FC];
    int n13FC;                                       // +0x13FC
};

bool sub_0000000140077D80();   // 0x0000000140077D80
void sub_00000001408761A0(void* pWidget, int nValue);   // 0x00000001408761A0

// 0x000000014156D0A0
void sub_000000014156D0A0(sub_000000014156D0A0_Widget* pWidget, int nValue)
{
    if (!sub_0000000140077D80() || !pWidget->n13FC)
    {
        sub_00000001408761A0(pWidget, nValue);
    }
}
