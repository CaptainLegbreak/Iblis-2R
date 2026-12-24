// Refreshes the node if it reports state 1, then, while it is enabled, updates each enabled child.

struct Node_0000000140C3F460
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Update();

    unsigned char aUnknown08[0x50 - 0x08];
    bool bEnabled;
    unsigned char aUnknown51[0x58 - 0x51];
    Node_0000000140C3F460** ppChildren;
    unsigned long long nChildren;
};

extern int g_0000000141C7D150;   // 0x0000000141C7D150
void sub_0000000140C3F4C0(void* pArg0, bool nArg); // 0x0000000140C3F4C0

// 0x0000000140C3F460
void sub_0000000140C3F460(Node_0000000140C3F460* pThis)
{
    if (g_0000000141C7D150 == 1)
        sub_0000000140C3F4C0(pThis, false);
    if (!pThis->bEnabled)
        return;
    Node_0000000140C3F460** const ppEnd = pThis->ppChildren + pThis->nChildren;
    for (Node_0000000140C3F460** ppChild = pThis->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        Node_0000000140C3F460* pChild = *ppChild;
        if (pChild->bEnabled)
            pChild->Update();
    }
}
