struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();                   // +0x30
    char pad008[0x50 - 0x08];
    bool active;                          // 0x50
};
struct Value_140C8A200
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Set(bool bOn);             // +0x38
};
struct Node_140C8A200
{
    Node_140C8A200* pParent;                 // 0x00
    Node_140C8A200* pRight;                  // 0x08
    Node_140C8A200* pLeft;                   // 0x10
    long long nColor;                       // 0x18
    unsigned char nKey;                     // 0x20
    Value_140C8A200 tValue;                  // 0x28
};
struct Map_140C8A200
{
    Node_140C8A200* pRoot;

    Node_140C8A200* End() { return reinterpret_cast<Node_140C8A200*>(this); }
    Node_140C8A200* Find(unsigned char nKey)
    {
        Node_140C8A200* pResult = End();
        Node_140C8A200* pNode = pRoot;
        while (pNode)
        {
            if (pNode->nKey >= nKey)
            {
                pResult = pNode;
                pNode = pNode->pRight;
            }
            else
                pNode = pNode->pLeft;
        }
        if (pResult != End() && !(nKey < pResult->nKey))
            return pResult;
        return End();
    }
};
struct Bindings_140C8A200
{
    char pad00[0x10];
    int nMode;                              // 0x10
    Map_140C8A200 tValues;                   // 0x18
};
struct Tabs_140C8A200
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
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Close();                   // +0xB8
    char pad008[0x208 - 0x08];
    int nMode;                              // 0x208
};
struct Panel_140C8A200
{
    char pad000[0x58];
    Widget** ppChildren;                    // 0x058
    unsigned long long nChildren;           // 0x060
    char pad068[0x170 - 0x68];
    Bindings_140C8A200* pBindings;           // 0x170
    Tabs_140C8A200* pTabs;                   // 0x178
    bool bClose;                            // 0x180
};
void sub_0000000140C9ACA0(Bindings_140C8A200* pBindings);   // 0x0000000140C9ACA0

inline void UpdateChildren(Panel_140C8A200* pThis)
{
    Widget** const ppEnd = pThis->ppChildren + pThis->nChildren;
    for (Widget** ppChild = pThis->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->active)
            (*ppChild)->Slot6();
    }
}

// Passes the call on to the visible children and keeps the bindings on the open tab.
// 0x0000000140C8A200
void sub_0000000140C8A200(Panel_140C8A200* pPanel)
{
    UpdateChildren(pPanel);
    Bindings_140C8A200* pBindings = pPanel->pBindings;
    if (pBindings && pPanel->pTabs)
    {
        pBindings->nMode = pPanel->pTabs->nMode;
        if (pBindings->nMode == 1)
        {
            Node_140C8A200* pNode = pBindings->tValues.Find(0x24);
            if (pNode != pBindings->tValues.End())
                pNode->tValue.Set(true);
        }
        sub_0000000140C9ACA0(pBindings);
        if (pPanel->bClose)
        {
            pPanel->pTabs->Close();
            pPanel->bClose = false;
        }
    }
}
