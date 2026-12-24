// Stores the new owner and tells both attached listeners: the first one plainly, the second one with the owner.
struct sub_0000000140EC5410_Listener
{
    virtual void Slot0();
    virtual void Notify(void* pOwner);
};

struct sub_0000000140EC5410_Node
{
    char unk0x00[0x10];
    void* pOwner;                                  // +0x10
    char unk0x18[0x08];
    sub_0000000140EC5410_Listener* pFirst;        // +0x20
    sub_0000000140EC5410_Listener* pSecond;       // +0x28
};

struct sub_0000000140EC5410_Plain
{
    virtual void Slot0();
    virtual void Notify();
};

// 0x0000000140EC5410
void sub_0000000140EC5410(sub_0000000140EC5410_Node* pThis, void* pOwner)
{
    pThis->pOwner = pOwner;
    if (pThis->pFirst)
        ((sub_0000000140EC5410_Plain*)pThis->pFirst)->Notify();
    if (pThis->pSecond)
        pThis->pSecond->Notify(pOwner);
}
