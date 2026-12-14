struct Target_140CD57E0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18();
    virtual void Select(void* pItem);   // 0x98
};
struct Item_140CD57E0
{
    unsigned char pad000[0x888];
    Target_140CD57E0* pTarget;   // 0x888
};
struct Screen_140CD57E0
{
    unsigned char pad000[0x118];
    int nMode;                    // 0x118
    bool bActive;                 // 0x11C
    unsigned char pad11D[0x208 - 0x11D];
    int nSide;                    // 0x208
    unsigned char pad20C[0x220 - 0x20C];
    Item_140CD57E0* pLeft;        // 0x220
    Item_140CD57E0* pRight;       // 0x228
};
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
void sub_00000001406B1890(void* pOwner, int nIndex, void* pArg1, int nMode);   // 0x00000001406B1890
// iblis: differs the fourth argument is a 32-bit mode (lea r9d), as in the unit that declares it void(void*,int,void*,int)
void sub_00000001406AFE00(Screen_140CD57E0* pScreen, int nIndex);   // 0x00000001406AFE00

static inline bool IsActiveMode_140CD57E0(Screen_140CD57E0* pScreen)
{
    return pScreen->bActive ? pScreen->nMode == 1 : false;
}

// 0x0000000140CD57E0
void sub_0000000140CD57E0(Screen_140CD57E0* pScreen, int nIndex)
{
    Item_140CD57E0* pItem = pScreen->nSide == 0 ? pScreen->pLeft : pScreen->pRight;
    if (g_0000000141EBE4B7 && IsActiveMode_140CD57E0(pScreen) && nIndex == 0 && pItem)
    {
        sub_00000001406B1890(pScreen, nIndex, 0, nIndex + 2);
        Target_140CD57E0* pTarget = pItem->pTarget;
        if (pTarget)
            pTarget->Select(*(void**)((char*)pTarget + 0x544));
        return;
    }
    sub_00000001406AFE00(pScreen, nIndex);
}
