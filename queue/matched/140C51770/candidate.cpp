// Runs the base update, then, if this element is shown, has every shown child update too.
struct Widget_0000000140C51770
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Update();
    char unk0x08[0x48];
    bool bShown;   // 0x50
    char unk0x51[0x07];
    Widget_0000000140C51770** pChildren;   // 0x58
    unsigned long long nChildren;   // 0x60
};

void sub_0000000140C54310(Widget_0000000140C51770* pObject);   // 0x0000000140C54310

// 0x0000000140C51770
void sub_0000000140C51770(Widget_0000000140C51770* pThis)
{
    sub_0000000140C54310(pThis);
    if (!pThis->bShown)
    {
        return;
    }
    Widget_0000000140C51770** pEnd = pThis->pChildren + pThis->nChildren;
    for (Widget_0000000140C51770** p = pThis->pChildren; p != pEnd; ++p)
    {
        if ((*p)->bShown)
        {
            (*p)->Update();
        }
    }
}
