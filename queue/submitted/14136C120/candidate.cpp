struct Listener_14136C120
{
    virtual void Slot0();
    virtual void Slot1(void* pContext, void* pItem, const char* szName);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5(void* pContext);
};

struct Target_14136C120
{
    char _pad00[0x20];
    Listener_14136C120 tListener;   // 0x20
    char _pad28[0x50 - 0x28];
    bool bFlag;                     // 0x50
};

struct Owner_14136C120
{
    void* pHeader;                  // 0x00
    Target_14136C120* pTarget;      // 0x08
    void* pContext;                 // 0x10
};

extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

// 0x000000014136C120
void sub_000000014136C120(Owner_14136C120* pOwner, void** ppItem)
{
    void* pItem = *ppItem;
    pOwner->pTarget->bFlag = false;
    if (pItem)
    {
        pOwner->pTarget->tListener.Slot1(pOwner->pContext, pItem, g_00000001415F6C40);
    }
    else
    {
        pOwner->pTarget->tListener.Slot5(pOwner->pContext);
    }
}
