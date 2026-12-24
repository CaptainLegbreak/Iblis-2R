bool sub_0000000140A317B0(void* p); // 0x0000000140A317B0

class Message_141220C50
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized() const;     // +0x20
};

struct Deletable_000000014121F930
{
    void* pVtbl;                            // 0x00
    char tExtensions[0x10];                 // 0x08
    char pad18[0x38 - 0x18];
    unsigned int nHasBits;                  // 0x38
    char pad3C[0x48 - 0x3C];
    Message_141220C50* pFirst;              // 0x48
    Message_141220C50* pSecond;             // 0x50

    bool HasBit(int nBit) const { return (nHasBits >> nBit) & 1; }
};
// The default instance.
extern Deletable_000000014121F930* Invitation_default_instance_;   // 0x0000000141D21260

// IsInitialized: the three required fields are set, both sub-messages are initialised, and so are the extensions.
// 0x0000000141220C50
bool sub_0000000141220C50(Deletable_000000014121F930* pThis)
{
    if ((pThis->nHasBits & 7) != 7)
        return false;
    if (pThis->HasBit(1))
    {
        const Message_141220C50* pMessage = pThis->pFirst ? pThis->pFirst : Invitation_default_instance_->pFirst;
        if (!pMessage->IsInitialized())
            return false;
    }
    if (pThis->HasBit(2))
    {
        const Message_141220C50* pMessage = pThis->pSecond ? pThis->pSecond : Invitation_default_instance_->pSecond;
        if (!pMessage->IsInitialized())
            return false;
    }
    if (!sub_0000000140A317B0(pThis->tExtensions))
        return false;
    return true;
}
