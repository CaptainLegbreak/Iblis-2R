struct Child_0000000140D09AC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Update();              // slot 6 (+0x30)

    unsigned char aUnknown08[0x50 - 0x08];
    bool bActive;                       // 0x50
};

struct Children_0000000140D09AC0
{
    Child_0000000140D09AC0** ppData;    // 0x00
    unsigned long long nSize;           // 0x08

    Child_0000000140D09AC0** begin() const { return ppData; }
    Child_0000000140D09AC0** end() const { return ppData + nSize; }
};

struct Linked_0000000140D09AC0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22();
    virtual void Refresh();             // slot 23 (+0xB8)
};

struct Panel_0000000140D09AC0
{
    unsigned char aUnknown000[0x58];
    Children_0000000140D09AC0 tChildren;   // 0x58
    unsigned char aUnknown068[0x168 - 0x68];
    Linked_0000000140D09AC0* pFirst;       // 0x168
    Linked_0000000140D09AC0* pSecond;      // 0x170
};

void sub_0000000140D09E70(Panel_0000000140D09AC0* pPanel);   // 0x0000000140D09E70

// Refreshes the panel's two linked widgets when present, runs its own update, then updates every active child.
// 0x0000000140D09AC0
void sub_0000000140D09AC0(Panel_0000000140D09AC0* pPanel)
{
    if (pPanel->pFirst)
        pPanel->pFirst->Refresh();
    if (pPanel->pSecond)
        pPanel->pSecond->Refresh();
    sub_0000000140D09E70(pPanel);
    for (Child_0000000140D09AC0* pChild : pPanel->tChildren)
    {
        if (pChild->bActive)
            pChild->Update();
    }
}
