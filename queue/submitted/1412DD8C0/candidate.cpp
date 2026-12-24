struct Listener_1412DD8C0
{
    virtual void Slot0();
    virtual void Slot1(void* pContext, void* pItem, const char* szName);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5(void* pContext);
};

struct Target_1412DD8C0
{
    char _pad00[0x20];
    Listener_1412DD8C0 tListener;   // 0x20
    char _pad28[0x58 - 0x28];
    bool bFlag;                     // 0x58
};

struct Owner_1412DD8C0
{
    void* pHeader;                  // 0x00
    Target_1412DD8C0* pTarget;      // 0x08
    void* pContext;                 // 0x10
};

// 0x00000001412DD8C0
void sub_00000001412DD8C0(Owner_1412DD8C0* pOwner, void** ppItem)
{
    void* pItem = *ppItem;
    pOwner->pTarget->bFlag = false;
    if (pItem)
    {
        pOwner->pTarget->tListener.Slot1(pOwner->pContext, pItem, "[INTERNAL] Failed agent request");
    }
    else
    {
        pOwner->pTarget->tListener.Slot5(pOwner->pContext);
    }
}
