struct Child_0000000140687870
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

struct Children_0000000140687870
{
    Child_0000000140687870** ppData;    // 0x00
    long long nSize;                    // 0x08

    Child_0000000140687870** begin() const { return ppData; }
    Child_0000000140687870** end() const { return ppData + nSize; }
};

struct Owner_0000000140687870
{
    unsigned char aUnknown000[0x58];
    Children_0000000140687870 tChildren;   // 0x58
    unsigned char aUnknown068[0x170 - 0x68];
    void* pQueue;                          // 0x170
};

bool sub_00000001400BD230(bool bFlag);   // 0x00000001400BD230
void sub_0000000140BBF8D0();   // 0x0000000140BBF8D0
void sub_000000014067FCD0(void* pQueue);   // 0x000000014067FCD0
extern bool g_0000000141D1C8E0;   // 0x0000000141D1C8E0

// Runs the optional global step when enabled, resets the owner's queue if it has one, then refreshes every active
// child.
// 0x0000000140687870
void sub_0000000140687870(Owner_0000000140687870* pOwner)
{
    if (sub_00000001400BD230(false) && g_0000000141D1C8E0)
        sub_0000000140BBF8D0();
    if (pOwner->pQueue)
        sub_000000014067FCD0(pOwner->pQueue);
    for (Child_0000000140687870* pChild : pOwner->tChildren)
    {
        if (pChild->bActive)
            pChild->Refresh();
    }
}
