struct sub_00000001407B2D20_Pipe;
struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140142650();   // 0x0000000140142650
int sub_00000001407B2D20(sub_00000001407B2D20_Pipe* pPipe);   // 0x00000001407B2D20
// iblis: differs only passed on to 0x1407B2D20 here, so the setting type is not needed
int sub_000000014009AA70(const char* szName);   // 0x000000014009AA70
void sub_00000001400F0180(int, void*, void*, void*, bool);   // 0x00000001400F0180
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern unsigned char g_0000000141DEBB2D;   // 0x0000000141DEBB2D

struct PanelGroup;
struct Panel_1405ED9A0 { char pad00[0x28]; };
void sub_00000001405ED9A0(PanelGroup* pGroup, void* pSelection);   // 0x00000001405ED9A0
struct UI { void** table; char pad08[0xB0]; bool pending; char pad0B9[0x17]; PanelGroup* pGroup; };
static UI* g_0000000141E076A8;   // 0x0000000141E076A8

struct Size_140604860 { int nCount; int nOther; };
struct Cell_140604860 { int nIndex; int nRow; };

struct List_140604860
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual Size_140604860 GetSize();                  // 0x80
    virtual bool IsSelectable(Cell_140604860 tCell);   // 0x88
    virtual void V18();
    virtual bool Select(Cell_140604860 tCell);         // 0x98

    char pad008[0x3C8 - 0x08];
    char tSelection[0x544 - 0x3C8];        // 0x3C8
    int nIndex;                            // 0x544
    int nRow;                              // 0x548

    void sub_0000000140604860();
};

__forceinline bool Call_140604860(List_140604860* pList, int nSlot, int nIndex)
{
    typedef bool (*CellFn)(List_140604860*, Cell_140604860);
    Cell_140604860 tCell;
    tCell.nIndex = nIndex;
    CellFn pfn = reinterpret_cast<CellFn>((*reinterpret_cast<void***>(pList))[nSlot]);
    tCell.nRow = pList->nRow;
    return pfn(pList, tCell);
}

// Calls the list's virtual at `nSlot` taking a cell (IsSelectable at 17, Select at 19) through its function pointer.
__forceinline bool Call_140604860(List_140604860* pList, int nSlot, int nIndex);

// Moves the cursor to the next selectable entry; when that selects something it plays the cursor sound and marks
// the UI, otherwise (or when the UI is not marked) it hands the current selection to the UI's group.
// 0x0000000140604860
void List_140604860::sub_0000000140604860()
{
    bool bSelected = false;
    int nLast = GetSize().nCount - 1;
    int i = nIndex;
    if (i < nLast)
    {
        do
        {
            ++i;
            if (i >= GetSize().nCount - 1)
                break;
        } while (!Call_140604860(this, 17, i));
        if (Call_140604860(this, 19, i))
        {
            if (g_0000000141DCF25F && !g_0000000141DEBB2D
                && sub_00000001407B2D20(reinterpret_cast<sub_00000001407B2D20_Pipe*>(sub_0000000140142650())))
            {
                int nSound = sub_000000014009AA70((const char*)((void*)"cursor_movement_hd"));
                if (nSound)
                    sub_00000001400F0180(nSound, nullptr, nullptr, nullptr, false);
            }
            bSelected = true;
        }
    }
    UI* pUI = g_0000000141E076A8;
    if (bSelected && pUI)
        pUI->pending = true;
    if (!pUI || !pUI->pending)
        sub_00000001405ED9A0(pUI->pGroup, tSelection);
}
