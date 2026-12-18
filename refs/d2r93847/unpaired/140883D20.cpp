// D2R-only (widget UI): runs 0x14086EEC0 on the two buttons at +0x970 and +0x1500, then 0x1408DB210 on the panel. Written from
// the disassembly.

struct D2ButtonWidgetStrc;

struct sub_0000000140883D20_Panel
{
    char _unk0x0000[0x970];
    unsigned char aFirstButton[0xB90];               // +0x970
    unsigned char aSecondButton[0x8];                // +0x1500
};

void sub_000000014086EEC0(D2ButtonWidgetStrc* pButton);   // 0x000000014086EEC0
void sub_00000001408DB210(sub_0000000140883D20_Panel* pPanel);   // 0x00000001408DB210

// 0x0000000140883D20
void sub_0000000140883D20(sub_0000000140883D20_Panel* pPanel)
{
    sub_000000014086EEC0(reinterpret_cast<D2ButtonWidgetStrc*>(pPanel->aFirstButton));
    sub_000000014086EEC0(reinterpret_cast<D2ButtonWidgetStrc*>(pPanel->aSecondButton));
    sub_00000001408DB210(pPanel);
}
