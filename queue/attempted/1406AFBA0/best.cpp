unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0

struct Message_1401F6AC0
{
    unsigned long long target;              // 0x00
    unsigned long long action;              // 0x08
    void* data;                             // 0x10
    bool flag;                              // 0x18
};
struct Input_1406AFBA0
{
    char pad0x00[0x10];
    int nKey;                               // 0x10
    int nState;                             // 0x14
};
struct Focus_1406AFBA0
{
    char pad0x00[0x190];
    void* pFocused;                         // 0x190
};
struct UI
{
    void** table;
    char pad[0xB0];
    bool pending;                             // 0xB8
    char pad0xB9[0x17];
    Focus_1406AFBA0* group;                // 0xD0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7

struct Item_1406AFBA0
{
    char pad000[0x55C];
    int nId;                                // 0x55C
};
struct Grid_1406AFBA0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void OnControllerInput(Input_1406AFBA0* pInput);
    virtual void Slot26();
    virtual void Move(int nDirection);
    char unk0x008[0xE0 - 0x08];
    int nLayout;                            // 0x0E0
    bool bInteractive;                      // 0x0E4
    char unk0x0E5[0x118 - 0xE5];
    int nSelected;                          // 0x118
    bool bHasFocus;                         // 0x11C
    char unk0x11D[0x1CC - 0x11D];
    int nVisible;                           // 0x1CC
    Item_1406AFBA0** ppItems;               // 0x1D0
    unsigned long long nItems;              // 0x1D8
    char unk0x1E0[0x1F0 - 0x1E0];
    int nCount;                             // 0x1F0
};
void sub_00000001406ACDF0(Grid_1406AFBA0* pGrid, Message_1401F6AC0* pMessage);   // 0x00000001406ACDF0
void sub_00000001406B1890(Grid_1406AFBA0* pOwner, int nIndex, void* pArg1, int nMode);   // 0x00000001406B1890
// iblis: differs the last argument is a small mode number

__forceinline Item_1406AFBA0* GetItemById_1406AFBA0(Grid_1406AFBA0* pGrid, int nId)
{
    int nVisible = pGrid->nVisible;
    if (!nVisible)
        return nullptr;
    Item_1406AFBA0** ppItems = pGrid->ppItems;
    unsigned long long nItems = pGrid->nItems;
    int nFirst = ppItems[0]->nId;
    if (nId < nFirst)
        return nullptr;
    if ((unsigned long long)(long long)nVisible >= nItems)
        nVisible = (int)nItems;
    if (nId > ppItems[nVisible - 1]->nId)
        return nullptr;
    int nIndex = nId - nFirst;
    if (nIndex < 0 || (unsigned long long)nIndex >= nItems)
        return nullptr;
    return ppItems[nIndex];
}

__forceinline bool IsFocused_1406AFBA0(UI* pUI, Item_1406AFBA0* pItem)
{
    return pItem && pUI->group->pFocused == pItem;
}

// Handles keys and controller buttons on a grid: home and end select the first and last entry, the arrows move along
// the grid's direction, and controller input goes to the grid. In controller mode only the focused grid takes input.
// 0x00000001406AFBA0
void sub_00000001406AFBA0(Grid_1406AFBA0* pGrid, Message_1401F6AC0* pMessage)
{
    sub_00000001406ACDF0(pGrid, pMessage);
    if (pMessage->target != sub_00000001400649B0("nputMessage", 0xaf64044c86023084ull))
        return;
    UI* pUI = g_0000000141EF6910;
    if (pUI && pUI->pending)
        return;
    int nCount = pGrid->nCount;
    if (nCount <= 0)
        return;
    Input_1406AFBA0* pInput = (Input_1406AFBA0*)pMessage->data;
    bool bFocused;
    if (pGrid->bHasFocus && IsFocused_1406AFBA0(pUI, GetItemById_1406AFBA0(pGrid, pGrid->nSelected)))
        bFocused = true;
    else
        bFocused = false;
    auto nKeyDown = sub_00000001400649B0("eyDown", 0xaf64064c860233eaull);
    unsigned long long nAction = pMessage->action;
    if (nAction == nKeyDown)
    {
        if (!pGrid->bInteractive || (g_0000000141EBE4B7 && !bFocused))
            return;
        switch (pInput->nKey)
        {
        case 0x23:
            sub_00000001406B1890(pGrid, nCount - 1, nullptr, 2);
            break;
        case 0x24:
            sub_00000001406B1890(pGrid, 0, nullptr, 2);
            break;
        case 0x25:
            if (pGrid->nLayout != 1)
                return;
            pGrid->Move(2);
            break;
        case 0x26:
            if (pGrid->nLayout != 2)
                return;
            pGrid->Move(0);
            break;
        case 0x27:
            if (pGrid->nLayout != 1)
                return;
            pGrid->Move(3);
            break;
        case 0x28:
            if (pGrid->nLayout != 2)
                return;
            pGrid->Move(1);
            break;
        default:
            return;
        }
        if (g_0000000141EF6910)
            g_0000000141EF6910->pending = true;
    }
    else if (nAction == sub_00000001400649B0("ontrollerActionBegin", 0xaf63fe4c86022652ull))
    {
        if (pInput->nState == 3 || !pGrid->bInteractive || (g_0000000141EBE4B7 && !bFocused))
            return;
        pGrid->OnControllerInput(pInput);
    }
}
