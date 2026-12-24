// Selects a tab by name: finds its index, marks only that tab selected, shows it (0x14061ABF0), then copies the
// tab's position into the current block and the block into the target.
struct View_14061B040 { const char* text; unsigned long long size; };
struct Widget_14061B040 { char unknown[0x7e8]; int count; };
long long sub_000000014061B040(Widget_14061B040* p, const View_14061B040* q);   // 0x000000014061B040

struct Block_14061AEA0
{
    unsigned char aData[0xA0];
};
struct Target_14061AEA0
{
    unsigned char pad00[0xB4];
    Block_14061AEA0 tBlock;                 // 0xB4
};
struct Rect_14061AEA0
{
    unsigned char aData[0x10];
};
struct Selector_14061ABF0
{
    void Select(int nOption);   // 0x000000014061ABF0
    unsigned char pad000[0x7D8];
    bool aSelected[16];                     // 0x7D8
    int nCount;                             // 0x7E8
    unsigned char pad7EC[0x7F8 - 0x7EC];
    Target_14061AEA0* pTarget;              // 0x7F8
    union
    {
        Block_14061AEA0 tBlock;             // 0x800
        struct
        {
            unsigned char pad800[0x8];
            Rect_14061AEA0 tRect;           // 0x808
        };
    };
    unsigned char pad8A0[0x928 - 0x8A0];
    Rect_14061AEA0 tShownRect;              // 0x928
};

// 0x000000014061AEA0
void sub_000000014061AEA0(Selector_14061ABF0* pTabs, const View_14061B040& tName)
{
    View_14061B040 tCopy;
    tCopy.text = tName.text;
    tCopy.size = tName.size;
    int nIndex = (int)sub_000000014061B040((Widget_14061B040*)pTabs, &tCopy);
    for (int i = 0; i < pTabs->nCount; ++i)
        pTabs->aSelected[i] = i == nIndex;
    pTabs->Select(nIndex);
    pTabs->tRect = pTabs->tShownRect;
    pTabs->pTarget->tBlock = pTabs->tBlock;
}
