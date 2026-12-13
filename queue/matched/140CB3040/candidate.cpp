// Runs the base update, then, if this element is shown, has every shown child update too.
struct sub_0000000140CB2ED0_Object
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Update();
    char unk0x08[0x48];
    bool bShown;   // 0x50
    char unk0x51[0x07];
    sub_0000000140CB2ED0_Object** pChildren;   // 0x58
    unsigned long long nChildren;   // 0x60
};

void sub_0000000140CB2F20(sub_0000000140CB2ED0_Object* pObject);   // 0x0000000140CB2F20

// 0x0000000140CB3040
void sub_0000000140CB3040(sub_0000000140CB2ED0_Object* pThis)
{
    sub_0000000140CB2F20(pThis);
    if (!pThis->bShown)
    {
        return;
    }
    sub_0000000140CB2ED0_Object** pEnd = pThis->pChildren + pThis->nChildren;
    for (sub_0000000140CB2ED0_Object** p = pThis->pChildren; p != pEnd; ++p)
    {
        if ((*p)->bShown)
        {
            (*p)->Update();
        }
    }
}
