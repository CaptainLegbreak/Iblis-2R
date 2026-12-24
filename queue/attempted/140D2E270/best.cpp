// 0x0000000140D2E270  lane 2r-djd1
// Passes a time step to every child that is active (has its +0x28 member set).
struct Child_140D2E270
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Update(float fDelta);          // slot 0x80

    char pad08[0x20];
    void* pActive;                              // 0x28
};

struct Owner_140D2E270
{
    char pad00[0xC0];
    int nChildren;                              // 0xC0
    Child_140D2E270* apChildren[1];             // 0xC8
};

// 0x0000000140D2E270
void sub_0000000140D2E270(Owner_140D2E270* pOwner, float fDelta)
{
    for (int i = 0; i < pOwner->nChildren; ++i)
    {
        Child_140D2E270* pChild = pOwner->apChildren[i];
        if (pChild->pActive)
            pChild->Update(fDelta);
    }
}
