struct Child_0000000140617E90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Refresh();             // slot 7 (+0x38)

    unsigned char aUnknown008[0x50 - 0x08];
    bool bActive;                       // 0x50
};

struct Children_0000000140617E90
{
    Child_0000000140617E90** ppData;    // 0x00
    long long nSize;                    // 0x08

    Child_0000000140617E90** begin() const { return ppData; }
    Child_0000000140617E90** end() const { return ppData + nSize; }
};

struct Owner_0000000140617E90
{
    unsigned char aUnknown000[0x58];
    Children_0000000140617E90 tChildren;   // 0x58
    unsigned char aUnknown068[0x170 - 0x68];
    void* pQueue;                          // 0x170
};

bool sub_00000001400A62C0(bool bFlag);   // 0x00000001400A62C0
void sub_0000000140B455C0();   // 0x0000000140B455C0
void sub_0000000140610380(void* pQueue);   // 0x0000000140610380
extern bool g_0000000141C2D730;   // 0x0000000141C2D730

// Runs the optional global step when enabled, resets the owner's queue if it has one, then refreshes every active
// child.
// 0x0000000140617E90
void sub_0000000140617E90(Owner_0000000140617E90* pOwner)
{
    if (sub_00000001400A62C0(false) && g_0000000141C2D730)
        sub_0000000140B455C0();
    if (pOwner->pQueue)
        sub_0000000140610380(pOwner->pQueue);
    for (Child_0000000140617E90* pChild : pOwner->tChildren)
    {
        if (pChild->bActive)
            pChild->Refresh();
    }
}
