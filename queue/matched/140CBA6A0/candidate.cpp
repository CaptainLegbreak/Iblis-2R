// Refreshes the node if it reports state 1, then, while it is enabled, updates each enabled child.

struct Node_0000000140CBA6A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Update();

    unsigned char aUnknown08[0x50 - 0x08];
    bool bEnabled;
    unsigned char aUnknown51[0x58 - 0x51];
    Node_0000000140CBA6A0** ppChildren;
    unsigned long long nChildren;
};

int sub_00000001400B32C0(Node_0000000140CBA6A0* pNode); // 0x00000001400B32C0
void sub_0000000140CBA710(void* pArg0, bool nArg); // 0x0000000140CBA710

// 0x0000000140CBA6A0
void sub_0000000140CBA6A0(Node_0000000140CBA6A0* pThis)
{
    if (sub_00000001400B32C0(pThis) == 1)
        sub_0000000140CBA710(pThis, false);
    if (!pThis->bEnabled)
        return;
    Node_0000000140CBA6A0** const ppEnd = pThis->ppChildren + pThis->nChildren;
    for (Node_0000000140CBA6A0** ppChild = pThis->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        Node_0000000140CBA6A0* pChild = *ppChild;
        if (pChild->bEnabled)
            pChild->Update();
    }
}
