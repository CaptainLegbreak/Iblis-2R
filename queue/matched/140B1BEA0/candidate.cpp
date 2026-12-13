class Node
{
public:
    virtual void Destroy(int bFree);
    Node* pNext;
    unsigned nRefs;
};

// 0x0000000140B1BEA0
void sub_0000000140B1BEA0(Node* p)
{
    for (;;)
    {
        Node* pNext = p->pNext;
        if (--p->nRefs == 0)
            p->Destroy(1);
        if (!pNext)
            break;
        p = pNext;
    }
}
