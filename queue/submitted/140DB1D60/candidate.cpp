// Runs every child's virtual step (slot 10) in order, stopping at the first error; each child that succeeds has
// flags 0x80 and 0x10 cleared and 0x40 set. Returns 0x24 when there is no first child.
struct Child_0000000140DB1D60
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual int Step();                     // +0x50
    char a08[0x44];
    unsigned int nFlags;                    // 0x4C
};

struct Owner_0000000140DB1D60
{
    char a00[0xC0];
    int nChildren;                          // 0xC0
    char aC4[0x04];
    Child_0000000140DB1D60* apChildren[1];  // 0xC8
};

// 0x0000000140DB1D60
int sub_0000000140DB1D60(Owner_0000000140DB1D60* pThis)
{
    Child_0000000140DB1D60** ppChild = pThis->apChildren;
    if (!*ppChild)
        return 0x24;
    for (int i = 0; i < pThis->nChildren; ++i, ++ppChild)
    {
        int nError = (*ppChild)->Step();
        if (nError)
            return nError;
        (*ppChild)->nFlags &= ~0x80u;
        (*ppChild)->nFlags &= ~0x10u;
        (*ppChild)->nFlags |= 0x40;
    }
    return 0;
}
