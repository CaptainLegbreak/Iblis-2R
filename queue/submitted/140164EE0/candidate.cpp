#include <stdint.h>
struct EnumType_0000000140122310
{
    char aUnknown00[0x10];
    EnumType_0000000140122310* pBase;       // 0x10
};

__declspec(noalias) EnumType_0000000140122310* sub_00000001401B0460();   // 0x00000001401B0460

struct IntPoint_140164EE0
{
    int x;
    int y;
};

struct IntRect_140164EE0
{
    IntRect_140164EE0() {}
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

struct Record_140214DE0
{
    char pad[0x11E];
    unsigned char nWidth;                   // 0x11E
    unsigned char nHeight;                  // 0x11F
};

__declspec(noalias) Record_140214DE0* sub_0000000140214DE0(uint8_t nVersion, uint32_t nIndex);   // 0x0000000140214DE0

struct Widget_140164EE0;

struct WidgetVtbl_140164EE0
{
    void* aSlots00[11];
    EnumType_0000000140122310* (*GetType)(Widget_140164EE0* pThis);                                                    // 0x58
    void* aSlots60[11];
    IntPoint_140164EE0* (*GetItemCell)(Widget_140164EE0* pThis, IntPoint_140164EE0* pOut, Unit* pItem);               // 0xB8
    void* aSlotsC0[6];
    IntRect_140164EE0* (*GetCellRect)(Widget_140164EE0* pThis, IntRect_140164EE0* pOut, unsigned long long nSize, IntPoint_140164EE0 tCell);   // 0xF0
};

struct Widget_140164EE0
{
    WidgetVtbl_140164EE0* pVtbl;
};

struct Focus_140164EE0
{
    char pad0x00[0x190];
    Widget_140164EE0* pFocused;             // 0x190
};

struct UI
{
    char pad[0xD0];
    Focus_140164EE0* group;                 // 0xD0
};

extern UI* g_0000000141E076A8;              // 0x0000000141E076A8
extern char g_0000000141DCF25F;             // 0x0000000141DCF25F
extern void* g_0000000141DEBB30;   // 0x0000000141DEBB30
// iblis: differs the same object under the type this unit uses

__declspec(noalias) Unit* sub_00000001401B10E0(Widget_140164EE0* pWidget, int nIndex);   // 0x00000001401B10E0
// iblis: differs the same parameters, under the types this unit uses
__declspec(noalias) void sub_0000000140165050(void* pCursor, int nFlags);   // 0x0000000140165050
__declspec(noalias) void sub_0000000140164DD0(int nX, int nY, void* pCursor, void* pArg, int nFlag);   // 0x0000000140164DD0

struct DefaultSize_140164EE0
{
    unsigned char nSize;
    unsigned char aPad[3];
};

// non-original: noalias on the declarations above stands in for what the whole-program build knew about the callees
// 0x0000000140164EE0
void sub_0000000140164EE0(void* pCursor, IntPoint_140164EE0 tCell, DefaultSize_140164EE0 tDefault)
{
    IntPoint_140164EE0* pMouse = (IntPoint_140164EE0*)&g_0000000141DEBB30;
    int nX = pMouse->x;
    int nY = pMouse->y;
    if (g_0000000141DCF25F)
    {
        Widget_140164EE0* pWidget = g_0000000141E076A8->group->pFocused;
        if (!pWidget)
        {
            sub_0000000140165050(pCursor, 0);
            return;
        }

        EnumType_0000000140122310* pWanted = sub_00000001401B0460();
        EnumType_0000000140122310* pType = pWidget->pVtbl->GetType(pWidget);
        while (pType && pType != pWanted)
            pType = pType->pBase;
        if (!pType || !sub_00000001401B10E0(pWidget, 0))
        {
            sub_0000000140165050(pCursor, 0);
            return;
        }

        Unit* pItem = sub_00000001401B10E0(pWidget, 0);
        unsigned char nWidth;
        unsigned char nHeight;
        Record_140214DE0* pRecord;
        if (pItem && pItem->type == 4 && (pRecord = sub_0000000140214DE0(pItem->tableIndex, pItem->dwClassId)) != nullptr)
        {
            nWidth = pRecord->nWidth;
            nHeight = pRecord->nHeight;
        }
        else
        {
            // non-original: volatile keeps the default size in the parameter's home, read once for each side, as the original has it
            nHeight = ((volatile DefaultSize_140164EE0&)tDefault).nSize;
            nWidth = ((volatile DefaultSize_140164EE0&)tDefault).nSize;
        }

        WidgetVtbl_140164EE0* pVtbl = pWidget->pVtbl;
        IntPoint_140164EE0* pCell = pVtbl->GetItemCell(pWidget, &tCell, pItem);
        IntRect_140164EE0 tRect;
        pVtbl->GetCellRect(pWidget, &tRect, nWidth | ((unsigned long long)nHeight << 32), *pCell);
        nX = tRect.x + tRect.w / 2;
        nY = tRect.y + tRect.h / 2;
    }

    sub_0000000140164DD0(nX, nY, pCursor, nullptr, 1);
}
