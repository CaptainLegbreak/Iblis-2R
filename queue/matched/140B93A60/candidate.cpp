// libcurl's Curl_splayremove: removes a node from the splay tree of timeouts (or from its list of same-key nodes)
// and stores the new root. Returns 0, 1 (bad arguments), 2 (node not in the tree) or 3 (corrupt list node).
struct Key_140B93870
{
    long long nHigh;                        // 0x00 (tv_sec)
    int nLow;                               // 0x08 (tv_usec)
};

struct Node_140B93870
{
    Node_140B93870* pLeft;                  // 0x00 smaller
    Node_140B93870* pRight;                 // 0x08 larger
    Node_140B93870* pSameNext;              // 0x10 samen
    Node_140B93870* pSamePrev;              // 0x18 samep
    Key_140B93870 tKey;                     // 0x20
    void* p30;                              // 0x30
};

inline int Compare_140B93870(const Key_140B93870& tA, const Key_140B93870& tB)
{
    if (tA.nHigh < tB.nHigh)
        return -1;
    if (tA.nHigh > tB.nHigh)
        return 1;
    if (tA.nLow < tB.nLow)
        return -1;
    if (tA.nLow > tB.nLow)
        return 1;
    return 0;
}

// Defined here (static, not inlined) so the compiler knows which registers it keeps, as LTCG did.
// 0x0000000140B93870
static __declspec(noinline) Node_140B93870* sub_0000000140B93870(Key_140B93870 tKey, Node_140B93870* pTree)
{
    Node_140B93870 tHeader;
    Node_140B93870* pLeftTail;
    Node_140B93870* pRightTail;
    Node_140B93870* pChild;

    if (!pTree)
        return pTree;
    tHeader.pLeft = tHeader.pRight = nullptr;
    pLeftTail = pRightTail = &tHeader;
    for (;;)
    {
        if (Compare_140B93870(tKey, pTree->tKey) < 0)
        {
            if (!pTree->pLeft)
                break;
            if (Compare_140B93870(tKey, pTree->pLeft->tKey) < 0)
            {
                pChild = pTree->pLeft;
                pTree->pLeft = pChild->pRight;
                pChild->pRight = pTree;
                pTree = pChild;
                if (!pTree->pLeft)
                    break;
            }
            pRightTail->pLeft = pTree;
            pRightTail = pTree;
            pTree = pTree->pLeft;
        }
        else if (Compare_140B93870(tKey, pTree->tKey) > 0)
        {
            if (!pTree->pRight)
                break;
            if (Compare_140B93870(tKey, pTree->pRight->tKey) > 0)
            {
                pChild = pTree->pRight;
                pTree->pRight = pChild->pLeft;
                pChild->pLeft = pTree;
                pTree = pChild;
                if (!pTree->pRight)
                    break;
            }
            pLeftTail->pRight = pTree;
            pLeftTail = pTree;
            pTree = pTree->pRight;
        }
        else
            break;
    }
    pLeftTail->pRight = pTree->pLeft;
    pRightTail->pLeft = pTree->pRight;
    pTree->pLeft = tHeader.pRight;
    pTree->pRight = tHeader.pLeft;
    return pTree;
}


#define CompareKeys_140B93A60(i, j) (((i).nHigh < (j).nHigh) ? -1 : \
                                    (((i).nHigh > (j).nHigh) ? 1 : \
                                    (((i).nLow < (j).nLow) ? -1 : \
                                    (((i).nLow > (j).nLow) ? 1 : 0))))

// 0x0000000140B93A60
int sub_0000000140B93A60(Node_140B93870* t, Node_140B93870* pRemove, Node_140B93870** ppNewRoot)
{
    static const Key_140B93870 KEY_NOTUSED = { -1, -1 };
    Node_140B93870* x;

    if (!t || !pRemove)
        return 1;

    if (CompareKeys_140B93A60(KEY_NOTUSED, pRemove->tKey) == 0)
    {
        if (pRemove->pSameNext == pRemove)
            return 3;

        pRemove->pSamePrev->pSameNext = pRemove->pSameNext;
        pRemove->pSameNext->pSamePrev = pRemove->pSamePrev;

        pRemove->pSameNext = pRemove;

        *ppNewRoot = t;
        return 0;
    }

    t = sub_0000000140B93870(pRemove->tKey, t);

    if (t != pRemove)
        return 2;

    x = t->pSameNext;
    if (x != t)
    {
        x->tKey = t->tKey;
        x->pRight = t->pRight;
        x->pLeft = t->pLeft;
        x->pSamePrev = t->pSamePrev;
        t->pSamePrev->pSameNext = x;
    }
    else
    {
        if (!t->pLeft)
            x = t->pRight;
        else
        {
            x = sub_0000000140B93870(pRemove->tKey, t->pLeft);
            x->pRight = t->pRight;
        }
    }

    *ppNewRoot = x;
    return 0;
}
