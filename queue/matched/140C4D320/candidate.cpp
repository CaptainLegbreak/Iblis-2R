// Releases the attached resource if there is one, then has every shown child run its own step.
struct Widget_0000000140C4D320
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6();
    virtual void Step();
    char unk0x08[0x48];
    bool bShown;   // 0x50
    char unk0x51[0x07];
    Widget_0000000140C4D320** pChildren;   // 0x58
    unsigned long long nChildren;   // 0x60
    char unk0x68[0x108];
    void* pResource;   // 0x170
};

bool sub_0000000140083750(void* pArg);   // 0x0000000140083750

// 0x0000000140C4D320
void sub_0000000140C4D320(Widget_0000000140C4D320* pThis)
{
    if (pThis->pResource)
    {
        sub_0000000140083750(pThis->pResource);
    }
    Widget_0000000140C4D320** pEnd = pThis->pChildren + pThis->nChildren;
    for (Widget_0000000140C4D320** p = pThis->pChildren; p != pEnd; ++p)
    {
        if ((*p)->bShown)
        {
            (*p)->Step();
        }
    }
}
