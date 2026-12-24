// Applies a configuration: copies its settings message into the member at +0xC0 (the default instance's when it
// has none) unless the configuration says to keep them, then passes the configuration to every handler.
struct Message_0000000141205B10
{
    void MergeFrom(const Message_0000000141205B10& from);   // 0x0000000141205B10
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Clear();                   // 0x18
};
struct Deletable_0000000141206720
{
    char aUnk00[0x18];
    Message_0000000141205B10* pSettings;          // 0x18
    int nKeep;                              // 0x20
};
extern Deletable_0000000141206720* LogonCompleteNotification_default_instance_;   // 0x0000000141D21158
struct Handler_1410B8E70
{
    virtual void Slot00();
    virtual void Apply(void* pContext, const Deletable_0000000141206720* pConfig);   // 0x08
};
struct Slot_1410B8E70
{
    unsigned long long nTagged;             // 0x00: heap handler with bit 0 set, else the handler lives here
    char aUnk08[0x20];

    Handler_1410B8E70* Get()
    {
        if (*reinterpret_cast<unsigned char*>(this) & 1)
            return reinterpret_cast<Handler_1410B8E70*>(nTagged & ~1ull);
        return reinterpret_cast<Handler_1410B8E70*>(this);
    }
};
struct Owner_1410B8E70
{
    char aUnk00[0x90];
    Slot_1410B8E70* pSlots;                 // 0x90
    unsigned long long nSlots;              // 0x98
    char aUnkA0[0x20];
    Message_0000000141205B10 tSettings;           // 0xC0
};
// 0x00000001410B8E70
void sub_00000001410B8E70(Owner_1410B8E70* pThis, void* pContext, const Deletable_0000000141206720* pConfig)
{
    if (!pConfig->nKeep)
    {
        const Message_0000000141205B10* pFrom = pConfig->pSettings;
        Message_0000000141205B10* pTarget = &pThis->tSettings;
        if (!pFrom)
            pFrom = LogonCompleteNotification_default_instance_->pSettings;
        if (pFrom != pTarget)
        {
            pTarget->Clear();
            pTarget->MergeFrom(*(const Message_0000000141205B10*)pFrom);
        }
    }
    for (unsigned long long i = 0; i < pThis->nSlots; ++i)
    {
        Slot_1410B8E70* pSlot = &pThis->pSlots[i];
        if (pSlot->Get())
            pSlot->Get()->Apply(pContext, pConfig);
    }
}
