// D2R-only (widget UI): when the widget has the focus, calls its virtual slot 29 first; then hands the widget to
// the function D2RLoader redirected to D2RCore. Written from the disassembly.

struct D2UIWidgetStrc;

struct D2UIWidgetVTable
{
    void* aUnknown[29];
    void (*pfVirtualE8)(D2UIWidgetStrc* pThis);   // +0xE8
};

struct D2UIWidgetStrc
{
    const D2UIWidgetVTable* pVTable;   // +0x00
};

bool sub_0000000140876160(D2UIWidgetStrc* pWidget);   // 0x0000000140876160
void sub_0000000143E2B83E_Unknown(D2UIWidgetStrc* pWidget);

// 0x00000001402AABB0
void sub_00000001402AABB0(D2UIWidgetStrc* pWidget)
{
    if (sub_0000000140876160(pWidget))
    {
        pWidget->pVTable->pfVirtualE8(pWidget);
    }

    sub_0000000143E2B83E_Unknown(pWidget);
}
