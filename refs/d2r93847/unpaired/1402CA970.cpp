// InventorySlotWidget.cpp: when the widget holds an item (+0x600), hands +0x5F8 to 0x140858990 on the member at
// +0x628; then runs the base 0x1402A8E60. Written from the disassembly.

struct sub_00000001402CA970_Widget
{
    char _unk0x000[0x5F8];
    void* p5F8;                                      // +0x5F8
    void* p600;                                      // +0x600
    char _unk0x608[0x20];
    unsigned char aMember628[0x8];                   // +0x628
};

void sub_0000000140858990(void* pMember, void* pValue, int nFlags);   // 0x0000000140858990
void sub_00000001402A8E60(sub_00000001402CA970_Widget* pWidget);   // 0x00000001402A8E60

// 0x00000001402CA970
void sub_00000001402CA970(sub_00000001402CA970_Widget* pWidget)
{
    if (pWidget->p600)
    {
        sub_0000000140858990(pWidget->aMember628, pWidget->p5F8, 0);
    }

    sub_00000001402A8E60(pWidget);
}
