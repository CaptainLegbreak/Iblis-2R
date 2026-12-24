// Adaptive Huffman weight update: from a leaf up to the root, bumps each node's weight and, when that leaves it
// heavier than the nodes after it in the weight-ordered list, swaps it with the last lighter node (list position
// and tree position both), counting the swaps.
struct HuffNode_140AABAA0;

struct TSLink_140AABAA0
{
    TSLink_140AABAA0* m_prevlink;   // +0x00
    void* m_next;                   // +0x08

    bool IsLinked() { return m_prevlink != 0; }

    HuffNode_140AABAA0* Next()
    {
        if (((__int64)m_next & 1) || !m_next)
            return 0;
        return (HuffNode_140AABAA0*)m_next;
    }

    TSLink_140AABAA0* NextLink()
    {
        if (((__int64)m_next & 1) || !m_next)
            return (TSLink_140AABAA0*)((__int64)m_next & ~(__int64)1);
        int nLinkOffset = (int)(__int64)this - (int)(__int64)m_prevlink->m_next;
        return (TSLink_140AABAA0*)((char*)m_next + nLinkOffset);
    }

    void Unlink()
    {
        if (IsLinked())
        {
            NextLink()->m_prevlink = m_prevlink;
            m_prevlink->m_next = m_next;
            m_prevlink = 0;
            m_next = 0;
        }
    }
};

struct HuffNode_140AABAA0
{
    TSLink_140AABAA0 m_link;            // +0x00
    int n10;                            // +0x10
    unsigned int nWeight;               // +0x14
    HuffNode_140AABAA0* pParent;        // +0x18
    HuffNode_140AABAA0* pChild;         // +0x20
};

struct HuffList_140AABAA0
{
    TSLink_140AABAA0 m_terminator;

    TSLink_140AABAA0* Link(HuffNode_140AABAA0* pNode)
    {
        return pNode ? &pNode->m_link : &m_terminator;
    }

    void LinkBefore(HuffNode_140AABAA0* pNode, HuffNode_140AABAA0* pExisting)
    {
        TSLink_140AABAA0* pLink = Link(pNode);
        if (pLink->IsLinked())
            pLink->Unlink();
        TSLink_140AABAA0* pExistingLink = Link(pExisting);
        TSLink_140AABAA0* pPrevLink = pExistingLink->m_prevlink;
        pLink->m_prevlink = pPrevLink;
        pLink->m_next = pPrevLink->m_next;
        pPrevLink->m_next = pNode;
        pExistingLink->m_prevlink = pLink;
    }
};

struct Huffman_140AABAA0
{
    int n00;
    int nSwaps;                         // +0x04
    char unk0x08[0x50A0 - 0x08];
    HuffList_140AABAA0 tList;           // +0x50A0
};

// 0x0000000140AABAA0
void sub_0000000140AABAA0(Huffman_140AABAA0* pThis, HuffNode_140AABAA0* pNode)
{
    for (; pNode; pNode = pNode->pParent)
    {
        ++pNode->nWeight;
        unsigned int nWeight = pNode->nWeight;
        HuffNode_140AABAA0* pLast = pNode;
        HuffNode_140AABAA0* pNext;
        while ((pNext = pLast->m_link.Next()) != 0 && pNext->nWeight < nWeight)
            pLast = pNext;
        if (pLast == pNode)
            continue;

        pThis->tList.LinkBefore(pLast, pNode);
        pThis->tList.LinkBefore(pNode, pNext);

        HuffNode_140AABAA0* pNodeParent = pNode->pParent;
        HuffNode_140AABAA0* pLastFirst = pLast->pParent->pChild;
        if (pNodeParent->pChild == pNode)
            pNodeParent->pChild = pLast;
        if (pLastFirst == pLast)
            pLast->pParent->pChild = pNode;
        HuffNode_140AABAA0* pParent = pNode->pParent;
        pNode->pParent = pLast->pParent;
        pLast->pParent = pParent;
        ++pThis->nSwaps;
    }
}
