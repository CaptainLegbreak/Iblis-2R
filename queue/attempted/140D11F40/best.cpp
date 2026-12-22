// A class descriptor: its parent at +0x10.
struct Class_140D11F40
{
    char unk0x00[0x10];
    Class_140D11F40* pParent;               // 0x10
};

Class_140D11F40* sub_0000000140672D80();   // 0x0000000140672D80

struct Node_140D11F40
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
    virtual Class_140D11F40* GetClass();    // slot 11 (+0x58)

    char unk0x08[0x58 - 0x08];
    Node_140D11F40** ppChildren;            // 0x58
    unsigned long long nChildren;           // 0x60
    char unk0x68[0x459 - 0x68];
    bool bFlag459;                          // 0x459

    Node_140D11F40* GetChild(int nIndex)
    {
        if (nIndex < 0 || (unsigned int)nIndex >= nChildren)
            return nullptr;
        return ppChildren[nIndex];
    }

    bool IsA(Class_140D11F40* pClass)
    {
        for (Class_140D11F40* p = GetClass(); p; p = p->pParent)
        {
            if (p == pClass)
                return true;
        }
        return false;
    }
};

// Walks the whole tree below the node: clears the flag at +0x459 on every child of the 0x140672D80 class, then
// recurses into it.
// 0x0000000140D11F40
void sub_0000000140D11F40(Node_140D11F40* pNode, bool bUnused)
{
    for (int i = 0; i < pNode->nChildren; ++i)
    {
        if (Node_140D11F40* pChild = pNode->GetChild(i))
        {
            if (pChild->IsA(sub_0000000140672D80()))
                pChild->bFlag459 = false;
        }
        sub_0000000140D11F40(pNode->GetChild(i), false);
    }
}
