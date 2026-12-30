// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140B3AC60
struct TreeNode_1400A00B0;
TreeNode_1400A00B0* sub_00000001400A00B0(TreeNode_1400A00B0* pNode);   // 0x00000001400A00B0
struct RBNode_1400A60F0
{
    RBNode_1400A60F0* pParent;      // 0x00
    RBNode_1400A60F0* pLeft;        // 0x08
    RBNode_1400A60F0* pRight;       // 0x10
    bool bBlack;                    // 0x18
};

static inline void RotateLeft_1400A60F0(RBNode_1400A60F0** ppRoot, RBNode_1400A60F0* pNode)
{
    RBNode_1400A60F0* pChild = pNode->pRight;
    pNode->pRight = pChild->pLeft;
    if (pChild->pLeft)
        pChild->pLeft->pParent = pNode;
    pChild->pParent = pNode->pParent;
    if (pNode == *ppRoot)
        *ppRoot = pChild;
    else if (pNode == pNode->pParent->pLeft)
        pNode->pParent->pLeft = pChild;
    else
        pNode->pParent->pRight = pChild;
    pChild->pLeft = pNode;
    pNode->pParent = pChild;
}

static inline void RotateRight_1400A60F0(RBNode_1400A60F0** ppRoot, RBNode_1400A60F0* pNode)
{
    RBNode_1400A60F0* pChild = pNode->pLeft;
    pNode->pLeft = pChild->pRight;
    if (pChild->pRight)
        pChild->pRight->pParent = pNode;
    pChild->pParent = pNode->pParent;
    if (pNode == *ppRoot)
        *ppRoot = pChild;
    else if (pNode == pNode->pParent->pRight)
        pNode->pParent->pRight = pChild;
    else
        pNode->pParent->pLeft = pChild;
    pChild->pRight = pNode;
    pNode->pParent = pChild;
}

namespace
{
// The verified rebalance, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x00000001400A60F0
__declspec(noinline) void sub_00000001400A60F0(RBNode_1400A60F0** ppRoot, RBNode_1400A60F0* pNode)
{
    while (pNode != *ppRoot && !pNode->pParent->bBlack)
    {
        RBNode_1400A60F0* pGrand = pNode->pParent->pParent;
        if (pNode->pParent == pGrand->pLeft)
        {
            RBNode_1400A60F0* pUncle = pGrand->pRight;
            if (pUncle && !pUncle->bBlack)
            {
                pNode->pParent->bBlack = true;
                pUncle->bBlack = true;
                pGrand->bBlack = false;
                pNode = pGrand;
            }
            else
            {
                if (pNode == pNode->pParent->pRight)
                {
                    pNode = pNode->pParent;
                    RotateLeft_1400A60F0(ppRoot, pNode);
                }
                pNode->pParent->bBlack = true;
                pGrand->bBlack = false;
                RotateRight_1400A60F0(ppRoot, pGrand);
            }
        }
        else
        {
            RBNode_1400A60F0* pUncle = pGrand->pLeft;
            if (pUncle && !pUncle->bBlack)
            {
                pNode->pParent->bBlack = true;
                pUncle->bBlack = true;
                pGrand->bBlack = false;
                pNode = pGrand;
            }
            else
            {
                if (pNode == pNode->pParent->pLeft)
                {
                    pNode = pNode->pParent;
                    RotateRight_1400A60F0(ppRoot, pNode);
                }
                pNode->pParent->bBlack = true;
                pGrand->bBlack = false;
                RotateLeft_1400A60F0(ppRoot, pGrand);
            }
        }
    }
    (*ppRoot)->bBlack = true;
}
}

// Values taken together.
struct Total_141480540
{
    unsigned long long nCount;                  // 0x00
    double f;                                   // 0x08

    __forceinline Total_141480540() : nCount(0), f(0) {}
    __forceinline Total_141480540(const Total_141480540& t) : nCount(t.nCount), f(t.f) {}
    __forceinline Total_141480540& operator=(const Total_141480540& t) { f = t.f; nCount = t.nCount; return *this; }
};
// Microseconds since the clock's start.
struct Time_141480540
{
    long long n;

    Time_141480540(const Time_141480540& t);
};
struct Clock
{
    virtual void Slot0();
    virtual Time_141480540 Now();
};
// The end of the period that a time falls in, in the unit of the period.
__forceinline unsigned long long PeriodEnd(const Time_141480540& t, unsigned long long nPeriod)
{
    const unsigned long long nMillis = nPeriod * 1000;
    return (nMillis + t.n / 1000000) / nMillis * nPeriod;
}
// How values are taken together: a sum, a mean, a most.
struct Way
{
    virtual void Slot0();
    virtual void Slot1();
    virtual Total_141480540 Add(double f, double fOld, unsigned long long nOld);
    virtual Total_141480540 Start(double f);
};
struct Node_141480540
{
    Node_141480540* pParent;                              // 0x00
    Node_141480540* pLeft;                                // 0x08
    Node_141480540* pRight;                               // 0x10
    bool bBlack;                                // 0x18
    unsigned long long nKey;                    // 0x20
    Total_141480540 t;                                    // 0x28
};
// Totals by the end of their period.
struct Totals
{
    Node_141480540* pRoot;                                // 0x00
    Node_141480540* pFirst;                               // 0x08
    Node_141480540* pLast;                                // 0x10
    bool bBlack;                                // 0x18
    unsigned long long nCount;                  // 0x20

    __forceinline Node_141480540* End() { return reinterpret_cast<Node_141480540*>(this); }
    __forceinline Node_141480540* LowerBound(const unsigned long long& nKey)
    {
        Node_141480540* p = pRoot;
        Node_141480540* pFound = End();
        while (p)
        {
            if (!(p->nKey < nKey))
            {
                pFound = p;
                p = p->pLeft;
            }
            else
                p = p->pRight;
        }
        return pFound;
    }
    __forceinline Node_141480540* Find(const unsigned long long& nKey)
    {
        Node_141480540* const p = LowerBound(nKey);
        if (p == End() || nKey < p->nKey)
            return End();
        return p;
    }
    struct Place
    {
        Node_141480540* pNode;
        Node_141480540** ppLink;
    };
    __forceinline Place FindPlace(const unsigned long long& nKey)
    {
        Node_141480540* pParent = End();
        Node_141480540* p = pRoot;
        bool bLess = true;
        while (p)
        {
            pParent = p;
            bLess = nKey < p->nKey;
            p = bLess ? p->pLeft : p->pRight;
        }
        if (!bLess)
        {
            if (pParent->nKey < nKey)
                return { pParent, &pParent->pRight };
            return { pParent, nullptr };
        }
        if (pParent == pFirst)
            return { pParent, &pParent->pLeft };
        Node_141480540* const pBefore = reinterpret_cast<Node_141480540*>(sub_00000001400A00B0(reinterpret_cast<TreeNode_1400A00B0*>(pParent)));
        if (pBefore->nKey < nKey)
            return { pParent, &pParent->pLeft };
        return { pBefore, nullptr };
    }
    __forceinline void Link(Node_141480540* pParent, Node_141480540** ppLink, Node_141480540* pNode)
    {
        ++nCount;
        pNode->pParent = pParent;
        pNode->pLeft = nullptr;
        pNode->pRight = nullptr;
        pNode->bBlack = false;
        if (pParent == End())
        {
            pRoot = pNode;
            pFirst = pNode;
            pLast = pNode;
        }
        else
        {
            *ppLink = pNode;
            if (pParent == pFirst && ppLink == &pParent->pLeft)
                pFirst = pNode;
            if (pParent == pLast && ppLink == &pParent->pRight)
                pLast = pNode;
        }
        sub_00000001400A60F0(reinterpret_cast<RBNode_1400A60F0**>(this), reinterpret_cast<RBNode_1400A60F0*>(pNode));
    }
    __forceinline Total_141480540& operator[](const unsigned long long& nKey) { return FindOrAdd(nKey)->t; }
    __forceinline Node_141480540* FindOrAdd(const unsigned long long& nKey)
    {
        const Place tPlace = FindPlace(nKey);
        if (!tPlace.ppLink)
            return tPlace.pNode;
        Node_141480540* const pNode = static_cast<Node_141480540*>(FOG_GetAllocator()->Allocate(sizeof(Node_141480540), 0x10));
        pNode->nKey = nKey;
        pNode->t.Total_141480540::Total_141480540();
        Link(tPlace.pNode, tPlace.ppLink, pNode);
        return pNode;
    }
};
struct Series_141480540
{
    virtual void Slot0();
    virtual void Slot1();
    virtual unsigned long long GetPeriod();
    Totals tTotals;                             // 0x08
    Way* pWay;                                  // 0x30
    char a38[0x90];
    Clock* pClock;                              // 0xc8

    __forceinline unsigned long long GetEnd()
    {
        const unsigned long long nPeriod = GetPeriod();
        const unsigned long long n = PeriodEnd(pClock->Now(), nPeriod);
        return n != 0 ? n : GetPeriod();    }
    void sub_0000000141480540(double f);
};
// Adds a value to the period that is running.
// 0x0000000141480540
void Series_141480540::sub_0000000141480540(double f)
{
    const unsigned long long nEnd = GetEnd();
    Node_141480540* const p = tTotals.Find(nEnd);
    if (p != tTotals.End())
    
    {
        const Total_141480540 t = pWay->Add(f, p->t.f, p->t.nCount);
        p->t = t;
    }
    else
        tTotals[nEnd] = pWay->Start(f);
}
