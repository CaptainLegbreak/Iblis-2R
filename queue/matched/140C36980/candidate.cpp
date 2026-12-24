// Runs the base update, then, if this element is shown, has every shown child update too.
struct sub_0000000140C36810_Object
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Update();
    char unk0x08[0x48];
    bool bShown;   // 0x50
    char unk0x51[0x07];
    sub_0000000140C36810_Object** pChildren;   // 0x58
    unsigned long long nChildren;   // 0x60
};

void sub_0000000140C36860(sub_0000000140C36810_Object* pObject);   // 0x0000000140C36860

// 0x0000000140C36980
void sub_0000000140C36980(sub_0000000140C36810_Object* pThis)
{
    sub_0000000140C36860(pThis);
    if (!pThis->bShown)
    {
        return;
    }
    sub_0000000140C36810_Object** pEnd = pThis->pChildren + pThis->nChildren;
    for (sub_0000000140C36810_Object** p = pThis->pChildren; p != pEnd; ++p)
    {
        if ((*p)->bShown)
        {
            (*p)->Update();
        }
    }
}
