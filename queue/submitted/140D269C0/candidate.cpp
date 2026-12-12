struct Handler_140D269C0
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Handle(void* pArg, const unsigned char* pKey);
};

struct Node_140D269C0
{
    Node_140D269C0* pRoot;                  // 0x00 (in the head node)
    Node_140D269C0* pLeft;                  // 0x08
    Node_140D269C0* pRight;                 // 0x10
    char pad18[0x08];
    unsigned char nKey;                     // 0x20
    Handler_140D269C0 handler;              // 0x28
};

struct Dispatcher_140D269C0
{
    char pad00[0x48];
    Node_140D269C0 head;                    // 0x48
};

// 0x0000000140D269C0
void sub_0000000140D269C0(Dispatcher_140D269C0* pDispatcher, void* pArg, const unsigned char* pKey)
{
    Node_140D269C0* pHead = &pDispatcher->head;
    unsigned char nKey = *pKey;
    Node_140D269C0* pFound = pHead;
    for (Node_140D269C0* pNode = pHead->pRoot; pNode;)
    {
        if (!(pNode->nKey < nKey))
        {
            pFound = pNode;
            pNode = pNode->pLeft;
        }
        else
            pNode = pNode->pRight;
    }
    if (pFound != pHead && !(nKey < pFound->nKey))
        pFound->handler.Handle(pArg, pKey);
}
