#include <stdint.h>
struct EnumType_000000014014D5A0
{
    char aUnknown00[0x10];
    EnumType_000000014014D5A0* pBase;       // 0x10
};

__declspec(noalias) EnumType_000000014014D5A0* sub_00000001401F2B80();   // 0x00000001401F2B80

struct IntPoint_1401A0520
{
    int x;
    int y;
};

struct IntRect_1401A0520
{
    IntRect_1401A0520() {}
    int x;
    int y;
    int w;
    int h;
};

struct Unit
{
    int type;                               // 0x00
    unsigned int dwClassId;                 // 0x04
    char pad08[0x1BD - 0x08];
    unsigned char tableIndex;               // 0x1BD
};

struct Record_14025BCE0
{
    char pad[0x11E];
    unsigned char nWidth;                   // 0x11E
    unsigned char nHeight;                  // 0x11F
};

__declspec(noalias) Record_14025BCE0* sub_000000014025BCE0(uint8_t nVersion, uint32_t nIndex);   // 0x000000014025BCE0

struct Widget_1401A0520;

struct WidgetVtbl_1401A0520
{
    void* aSlots00[11];
    EnumType_000000014014D5A0* (*GetType)(Widget_1401A0520* pThis);                                                    // 0x58
    void* aSlots60[11];
    IntPoint_1401A0520* (*GetItemCell)(Widget_1401A0520* pThis, IntPoint_1401A0520* pOut, Unit* pItem);               // 0xB8
    void* aSlotsC0[6];
    IntRect_1401A0520* (*GetCellRect)(Widget_1401A0520* pThis, IntRect_1401A0520* pOut, unsigned long long nSize, IntPoint_1401A0520 tCell);   // 0xF0
};

struct Widget_1401A0520
{
    WidgetVtbl_1401A0520* pVtbl;
};

struct Focus_1401A0520
{
    char pad0x00[0x190];
    Widget_1401A0520* pFocused;             // 0x190
};

struct UI
{
    char pad[0xD0];
    Focus_1401A0520* group;                 // 0xD0
};

extern UI* g_0000000141EF6910;              // 0x0000000141EF6910
extern char g_0000000141EBE4B7;             // 0x0000000141EBE4B7
extern void* g_0000000141EDADD0;   // 0x0000000141EDADD0
// iblis: differs the same object under the type this unit uses

__declspec(noalias) Unit* sub_00000001401F38F0(Widget_1401A0520* pWidget, int nIndex);   // 0x00000001401F38F0
__declspec(noalias) void sub_00000001401A0690(void* pCursor, int nFlags);   // 0x00000001401A0690
__declspec(noalias) void sub_00000001401A0330(int nX, int nY, void* pCursor, void* pArg, int nFlag);   // 0x00000001401A0330

struct DefaultSize_1401A0520
{
    unsigned char nSize;
    unsigned char aPad[3];
};

// non-original: noalias on the declarations above stands in for what the whole-program build knew about the callees
// 0x00000001401A0520
void sub_00000001401A0520(void* pCursor, IntPoint_1401A0520 tCell, DefaultSize_1401A0520 tDefault)
{
    IntPoint_1401A0520* pMouse = (IntPoint_1401A0520*)&g_0000000141EDADD0;
    int nX = pMouse->x;
    int nY = pMouse->y;
    if (g_0000000141EBE4B7)
    {
        Widget_1401A0520* pWidget = g_0000000141EF6910->group->pFocused;
        if (!pWidget)
        {
            sub_00000001401A0690(pCursor, 0);
            return;
        }

        EnumType_000000014014D5A0* pWanted = sub_00000001401F2B80();
        EnumType_000000014014D5A0* pType = pWidget->pVtbl->GetType(pWidget);
        while (pType && pType != pWanted)
            pType = pType->pBase;
        if (!pType || !sub_00000001401F38F0(pWidget, 0))
        {
            sub_00000001401A0690(pCursor, 0);
            return;
        }

        Unit* pItem = sub_00000001401F38F0(pWidget, 0);
        unsigned char nWidth;
        unsigned char nHeight;
        Record_14025BCE0* pRecord;
        if (pItem && pItem->type == 4 && (pRecord = sub_000000014025BCE0(pItem->tableIndex, pItem->dwClassId)) != nullptr)
        {
            nWidth = pRecord->nWidth;
            nHeight = pRecord->nHeight;
        }
        else
        {
            // non-original: volatile keeps the default size in the parameter's home, read once for each side, as the original has it
            nHeight = ((volatile DefaultSize_1401A0520&)tDefault).nSize;
            nWidth = ((volatile DefaultSize_1401A0520&)tDefault).nSize;
        }

        WidgetVtbl_1401A0520* pVtbl = pWidget->pVtbl;
        IntPoint_1401A0520* pCell = pVtbl->GetItemCell(pWidget, &tCell, pItem);
        IntRect_1401A0520 tRect;
        pVtbl->GetCellRect(pWidget, &tRect, nWidth | ((unsigned long long)nHeight << 32), *pCell);
        nX = tRect.x + tRect.w / 2;
        nY = tRect.y + tRect.h / 2;
    }

    sub_00000001401A0330(nX, nY, pCursor, nullptr, 1);
}
