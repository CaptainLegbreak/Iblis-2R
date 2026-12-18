// Runs 0x1408760E0 on the widget; when it has an element at +0xB68, hands it to 0x140868230 on the UI system's
// member 0x140846020 returns. Written from the disassembly.

struct sub_00000001402A8E40_Widget
{
    char _unk0x000[0xB68];
    void* pB68;                                      // +0xB68
};

void sub_00000001408760E0(sub_00000001402A8E40_Widget* pWidget);   // 0x00000001408760E0
struct D2UIManagerStrc;
D2UIManagerStrc* sub_0000000140846020();   // 0x0000000140846020
void sub_0000000140868230(D2UIManagerStrc* pManager, void* pElement);   // 0x0000000140868230

// 0x000000014086F7F0
void sub_000000014086F7F0(sub_00000001402A8E40_Widget* pWidget)
{
    sub_00000001408760E0(pWidget);
    if (pWidget->pB68)
    {
        D2UIManagerStrc* pManager = sub_0000000140846020();
        sub_0000000140868230(pManager, pWidget->pB68);
    }
}
