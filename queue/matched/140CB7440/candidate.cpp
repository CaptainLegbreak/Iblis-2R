struct Child_0000000140CB7440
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

struct Children_0000000140CB7440
{
    Child_0000000140CB7440** ppData;    // 0x00
    unsigned long long nSize;           // 0x08

    Child_0000000140CB7440** begin() const { return ppData; }
    Child_0000000140CB7440** end() const { return ppData + nSize; }
};

struct Manager_0000000140CB7440
{
    unsigned char aUnknown00[0x58];
    Children_0000000140CB7440 tChildren;   // 0x58
};

extern bool g_0000000141EAB004;   // 0x0000000141EAB004
struct OptionalInt_140CB6940;
extern OptionalInt_140CB6940 g_0000000141EAB000;   // 0x0000000141EAB000
void sub_0000000140CB7520(Manager_0000000140CB7440* pManager, int nValue);   // 0x0000000140CB7520
void sub_0000000140147CC0(char nCode);   // 0x0000000140147CC0
void sub_0000000140CB87E0(Manager_0000000140CB7440* pManager);   // 0x0000000140CB87E0

// Applies the pending value once if one is waiting, runs the 0x3E step and the manager's own update, then updates
// every active child.
// 0x0000000140CB7440
void sub_0000000140CB7440(Manager_0000000140CB7440* pManager)
{
    if (g_0000000141EAB004)
    {
        sub_0000000140CB7520(pManager, (*(int*)&g_0000000141EAB000));
        g_0000000141EAB004 = false;
    }
    sub_0000000140147CC0(0x3E);
    sub_0000000140CB87E0(pManager);
    for (Child_0000000140CB7440* pChild : pManager->tChildren)
    {
        if (pChild->bActive)
            pChild->Update();
    }
}
