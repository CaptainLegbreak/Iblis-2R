struct sub_0000000140823E40_Pipe;
struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_0000000140170DF0();   // 0x0000000140170DF0
int sub_0000000140823E40(sub_0000000140823E40_Pipe* pPipe);   // 0x0000000140823E40
// iblis: differs only passed on to 0x140823E40 here, so the setting type is not needed
int sub_00000001400AB7F0(const char* szName);   // 0x00000001400AB7F0
void sub_000000014010F530(int, void*, void*, void*, bool);   // 0x000000014010F530
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern unsigned char g_0000000141EDADCD;   // 0x0000000141EDADCD

struct PanelGroup;
struct Panel_14065D360 { char pad00[0x28]; };
void sub_000000014065D360(PanelGroup* pGroup, void* pSelection);   // 0x000000014065D360
struct UI { void** table; char pad08[0xB0]; bool pending; char pad0B9[0x17]; PanelGroup* pGroup; };
static UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct Size_140674110 { int nCount; int nOther; };
struct Cell_140674110 { int nIndex; int nRow; };

struct List_140674110
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual Size_140674110 GetSize();                  // 0x80
    virtual bool IsSelectable(Cell_140674110 tCell);   // 0x88
    virtual void V18();
    virtual bool Select(Cell_140674110 tCell);         // 0x98

    char pad008[0x3C8 - 0x08];
    char tSelection[0x544 - 0x3C8];        // 0x3C8
    int nIndex;                            // 0x544
    int nRow;                              // 0x548

    void sub_0000000140674110();
};

__forceinline bool Call_140674110(List_140674110* pList, int nSlot, int nIndex)
{
    typedef bool (*CellFn)(List_140674110*, Cell_140674110);
    Cell_140674110 tCell;
    tCell.nIndex = nIndex;
    CellFn pfn = reinterpret_cast<CellFn>((*reinterpret_cast<void***>(pList))[nSlot]);
    tCell.nRow = pList->nRow;
    return pfn(pList, tCell);
}

// Calls the list's virtual at `nSlot` taking a cell (IsSelectable at 17, Select at 19) through its function pointer.
__forceinline bool Call_140674110(List_140674110* pList, int nSlot, int nIndex);

// Moves the cursor to the next selectable entry; when that selects something it plays the cursor sound and marks
// the UI, otherwise (or when the UI is not marked) it hands the current selection to the UI's group.
// 0x0000000140674110
void List_140674110::sub_0000000140674110()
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
        } while (!Call_140674110(this, 17, i));
        if (Call_140674110(this, 19, i))
        {
            if (g_0000000141EBE4B7 && !g_0000000141EDADCD
                && sub_0000000140823E40(reinterpret_cast<sub_0000000140823E40_Pipe*>(sub_0000000140170DF0())))
            {
                int nSound = sub_00000001400AB7F0((const char*)((void*)"cursor_movement_hd"));
                if (nSound)
                    sub_000000014010F530(nSound, nullptr, nullptr, nullptr, false);
            }
            bSelected = true;
        }
    }
    UI* pUI = g_0000000141EF6910;
    if (bSelected && pUI)
        pUI->pending = true;
    if (!pUI || !pUI->pending)
        sub_000000014065D360(pUI->pGroup, tSelection);
}
