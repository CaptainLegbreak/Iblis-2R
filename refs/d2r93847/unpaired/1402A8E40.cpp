// InventoryItemWidget.cpp: runs 0x1408760E0 on the widget, then its virtual function at +0xE8.

struct sub_00000001402A8E40_Widget;

struct sub_00000001402A8E40_VTable
{
    void* pfUnknown[0x1D];                                            // +0x00
    void (*pfFunction)(sub_00000001402A8E40_Widget* pThis);          // +0xE8
};

struct sub_00000001402A8E40_Widget
{
    sub_00000001402A8E40_VTable* pVTable;            // +0x00
};

void sub_00000001408760E0(sub_00000001402A8E40_Widget* pWidget);   // 0x00000001408760E0

// 0x00000001402A8E40
void sub_00000001402A8E40(sub_00000001402A8E40_Widget* pWidget)
{
    sub_00000001408760E0(pWidget);
    pWidget->pVTable->pfFunction(pWidget);
}
