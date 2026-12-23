// Applies a configuration: copies its settings message into the member at +0xC0 (the default instance's when it
// has none) unless the configuration says to keep them, then passes the configuration to every handler.
struct Message_000000014128A660
{
    void MergeFrom(const Message_000000014128A660& from);   // 0x000000014128A660
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Clear();                   // 0x18
};
struct Deletable_000000014128B270
{
    char aUnk00[0x18];
    Message_000000014128A660* pSettings;          // 0x18
    int nKeep;                              // 0x20
};
extern Deletable_000000014128B270* LogonCompleteNotification_default_instance_;   // 0x0000000141E10380
// iblis: differs the configuration message's default instance, read here for its settings field
struct Handler_14113D4B0
{
    virtual void Slot00();
    virtual void Apply(void* pContext, const Deletable_000000014128B270* pConfig);   // 0x08
};
struct Slot_14113D4B0
{
    unsigned long long nTagged;             // 0x00: heap handler with bit 0 set, else the handler lives here
    char aUnk08[0x20];

    Handler_14113D4B0* Get()
    {
        if (*reinterpret_cast<unsigned char*>(this) & 1)
            return reinterpret_cast<Handler_14113D4B0*>(nTagged & ~1ull);
        return reinterpret_cast<Handler_14113D4B0*>(this);
    }
};
struct Owner_14113D4B0
{
    char aUnk00[0x90];
    Slot_14113D4B0* pSlots;                 // 0x90
    unsigned long long nSlots;              // 0x98
    char aUnkA0[0x20];
    Message_000000014128A660 tSettings;           // 0xC0
};
// 0x000000014113D4B0
void sub_000000014113D4B0(Owner_14113D4B0* pThis, void* pContext, const Deletable_000000014128B270* pConfig)
{
    if (!pConfig->nKeep)
    {
        const Message_000000014128A660* pFrom = pConfig->pSettings;
        Message_000000014128A660* pTarget = &pThis->tSettings;
        if (!pFrom)
            pFrom = LogonCompleteNotification_default_instance_->pSettings;
        if (pFrom != pTarget)
        {
            pTarget->Clear();
            pTarget->MergeFrom(*(const Message_000000014128A660*)pFrom);
        }
    }
    for (unsigned long long i = 0; i < pThis->nSlots; ++i)
    {
        Slot_14113D4B0* pSlot = &pThis->pSlots[i];
        if (pSlot->Get())
            pSlot->Get()->Apply(pContext, pConfig);
    }
}
