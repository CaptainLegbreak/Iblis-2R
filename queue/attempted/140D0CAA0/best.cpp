struct Item_140D0CAA0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06();
    virtual void Stop();                    // 0x38
    char unk0x08[0x50 - 0x08];
    bool bActive;                           // 0x50
};

struct Entry_140D0CAA0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06();
    virtual void Release(int nFlags);       // 0x38
};

// A tree node's links: parent, left, right.
struct NodeBase_140D0CAA0
{
    NodeBase_140D0CAA0* pParent;            // 0x00
    NodeBase_140D0CAA0* pLeft;              // 0x08
    NodeBase_140D0CAA0* pRight;             // 0x10
};

struct Node_140D0CAA0 : NodeBase_140D0CAA0
{
    char unk0x18[0x28 - 0x18];
    Entry_140D0CAA0 tValue;                 // 0x28
};

inline NodeBase_140D0CAA0* Next_140D0CAA0(NodeBase_140D0CAA0* pNode)
{
    if (pNode->pRight)
    {
        pNode = pNode->pRight;
        while (pNode->pLeft)
            pNode = pNode->pLeft;
    }
    else
    {
        NodeBase_140D0CAA0* pTemp = pNode->pParent;
        while (pNode == pTemp->pRight)
        {
            pNode = pTemp;
            pTemp = pTemp->pParent;
        }
        if (pNode->pRight != pTemp)
            pNode = pTemp;
    }
    return pNode;
}

struct Registry_140D0CAA0
{
    char unk0x00[0x18];
    NodeBase_140D0CAA0 tAnchor;             // 0x18 (its left is the first node)
    char unk0x30[0x58 - 0x30];
    Entry_140D0CAA0* pExtra;                // 0x58
};

struct Device_140D0CAA0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21();
    virtual void Halt();                    // 0xB0
};

struct Owner_140D0CAA0
{
    char unk0x00[0x58];
    Item_140D0CAA0** ppItems;               // 0x58
    unsigned long long nItems;              // 0x60
    char unk0x68[0x170 - 0x68];
    Registry_140D0CAA0* pRegistry;          // 0x170
    Device_140D0CAA0* pDevice;              // 0x178

    void StopAll();
};

// Stops every active item, releases every registered entry and the extra one, then halts the device.
// 0x0000000140D0CAA0
void Owner_140D0CAA0::StopAll()
{
    for (Item_140D0CAA0** pp = ppItems, **ppEnd = ppItems + nItems; pp != ppEnd; ++pp)
    {
        if ((*pp)->bActive)
            (*pp)->Stop();
    }
    if (Registry_140D0CAA0* pReg = pRegistry)
    {
        for (NodeBase_140D0CAA0* pNode = pReg->tAnchor.pLeft; pNode != &pReg->tAnchor; pNode = Next_140D0CAA0(pNode))
            static_cast<Node_140D0CAA0*>(pNode)->tValue.Release(0);
        if (pReg->pExtra)
        {
            pReg->pExtra->Release(0);
            pReg->pExtra = nullptr;
        }
    }
    if (pDevice)
        pDevice->Halt();
}
