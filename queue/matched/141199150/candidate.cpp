struct Message_141199150
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};

struct Holder_141199150
{
    void* pVtable;                // 0x00
    char pad08[0x8];
    unsigned int nHasBits;        // 0x10
    char pad14[0xC];
    Message_141199150* pChild;    // 0x20
};

extern Holder_141199150* g_0000000141E0F988;   // 0x0000000141E0F988

// Both required fields are set and the child message is initialized.
// 0x0000000141199150
bool sub_0000000141199150(Holder_141199150* pHolder)
{
    const unsigned int nHasBits = pHolder->nHasBits;
    if ((nHasBits & 3) != 3)
        return false;
    const bool bHasChild = ((nHasBits >> 1) & 1) != 0;
    if (bHasChild)
    {
        Message_141199150* pChild = pHolder->pChild ? pHolder->pChild : g_0000000141E0F988->pChild;
        if (!pChild->IsInitialized())
            return false;
    }
    return true;
}
