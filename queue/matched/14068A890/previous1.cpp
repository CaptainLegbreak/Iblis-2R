// Selects a tab by name: finds its index, marks only that tab selected, shows it (0x14068A5E0), then copies the
// tab's position into the current block and the block into the target.
struct View_14068AA30 { const char* text; unsigned long long size; };
struct Widget_14068AA30 { char unknown[0x7e8]; int count; };
long long sub_000000014068AA30(Widget_14068AA30* p, const View_14068AA30* q);   // 0x000000014068AA30

struct Block_14068A890
{
    unsigned char aData[0xA0];
};
struct Target_14068A890
{
    unsigned char pad00[0xB4];
    Block_14068A890 tBlock;                 // 0xB4
};
struct Rect_14068A890
{
    unsigned char aData[0x10];
};
struct Tabs_14068A890
{
    unsigned char pad000[0x7D8];
    bool aSelected[16];                     // 0x7D8
    int nCount;                             // 0x7E8
    unsigned char pad7EC[0x7F8 - 0x7EC];
    Target_14068A890* pTarget;              // 0x7F8
    union
    {
        Block_14068A890 tBlock;             // 0x800
        struct
        {
            unsigned char pad800[0x8];
            Rect_14068A890 tRect;           // 0x808
        };
    };
    unsigned char pad8A0[0x928 - 0x8A0];
    Rect_14068A890 tShownRect;              // 0x928
};
void sub_000000014068A5E0(Tabs_14068A890* pTabs, int nIndex);   // 0x000000014068A5E0

// 0x000000014068A890
void sub_000000014068A890(Tabs_14068A890* pTabs, const View_14068AA30& tName)
{
    View_14068AA30 tCopy;
    tCopy.text = tName.text;
    tCopy.size = tName.size;
    int nIndex = (int)sub_000000014068AA30((Widget_14068AA30*)pTabs, &tCopy);
    for (int i = 0; i < pTabs->nCount; ++i)
        pTabs->aSelected[i] = i == nIndex;
    sub_000000014068A5E0(pTabs, nIndex);
    pTabs->tRect = pTabs->tShownRect;
    pTabs->pTarget->tBlock = pTabs->tBlock;
}
