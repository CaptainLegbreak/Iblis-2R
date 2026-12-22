// Copied from the verified 0x141500AE0 unit (the branch-freeing helper).
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Node_0000000141500AE0
{
    void* pUnknown00;
    Node_0000000141500AE0* pRight;          // 0x08
    Node_0000000141500AE0* pLeft;           // 0x10
    unsigned char aUnknown18[0x08];
    unsigned char aValue[0x08];             // 0x20
};

void sub_0000000141500D50(void* pValue);   // 0x0000000141500D50
// iblis: differs it is a destructor, called here as a plain function: a destructor call gives this function another register order
void sub_0000000141500AE0(void* pTree, Node_0000000141500AE0* pNode);   // 0x0000000141500AE0
Node_0000000141500AE0* sub_0000000141500C40(void* pTree, Node_0000000141500AE0* pSource, Node_0000000141500AE0* pParent);   // 0x0000000141500C40

// A red-black tree whose header doubles as the end node: root, then the two extreme nodes, then the node count.
// The extremes follow the same links the verified unit calls pRight (+0x08) and pLeft (+0x10).
struct Tree_141500B50
{
    Node_0000000141500AE0* pRoot;           // 0x00
    Node_0000000141500AE0* pFirst;          // 0x08
    Node_0000000141500AE0* pLast;           // 0x10
    unsigned char aUnknown18[0x08];
    unsigned long long nCount;              // 0x20

    Node_0000000141500AE0* Header() { return reinterpret_cast<Node_0000000141500AE0*>(this); }
    void Erase(Node_0000000141500AE0* pNode)
    {
        while (pNode)
        {
            sub_0000000141500AE0(this, pNode->pRight);
            Node_0000000141500AE0* pNext = pNode->pLeft;
            sub_0000000141500D50(pNode->aValue);
            sub_0000000140BB4BD0()->Free(pNode);
            pNode = pNext;
        }
    }
    void Clear()
    {
        Erase(pRoot);
        pRoot = 0;
        nCount = 0;
        pFirst = Header();
        pLast = Header();
    }
    Tree_141500B50& operator=(const Tree_141500B50& tOther);
};

// 0x0000000141500B50
Tree_141500B50& Tree_141500B50::operator=(const Tree_141500B50& tOther)
{
    if (this != &tOther)
    {
        Clear();
        if (tOther.pRoot)
        {
            pRoot = sub_0000000141500C40(this, tOther.pRoot, Header());
            Node_0000000141500AE0* pNode = pRoot;
            if (pNode->pRight)
            {
                do
                {
                    pNode = pNode->pRight;
                } while (pNode->pRight);
            }
            pFirst = pNode;
            pNode = pRoot;
            while (pNode->pLeft)
                pNode = pNode->pLeft;
            pLast = pNode;
            nCount = tOther.nCount;
        }
    }
    return *this;
}
