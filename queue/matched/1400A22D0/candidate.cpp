// iblis: std:c++17
extern "C" void* memmove(void* pDest, const void* pSrc, unsigned long long nSize);

struct Node_1400A22D0
{
    Node_1400A22D0* pParent;                // 0x00
    Node_1400A22D0* pLeft;                  // 0x08
    Node_1400A22D0* pRight;                 // 0x10
    char nColor;                            // 0x18
    char unk0x19[7];
    bool bSkip;                             // 0x20
    short nValue22;                         // 0x22
    short nValue24;                         // 0x24
    short unk0x26;
    short nValue28;                         // 0x28
};

struct Tree_1400A22D0
{
    Node_1400A22D0* pRoot;                  // 0x00
    Node_1400A22D0* pLeftmost;              // 0x08
    Node_1400A22D0* pRightmost;             // 0x10
};

// Walks the tree in order (the header's rightmost link stops the climb at the end).
struct Iterator_1400A22D0
{
    Node_1400A22D0* pNode;                  // 0x00

    __forceinline Iterator_1400A22D0& operator++()
    {
        pNode = Next(pNode);
        return *this;
    }
    static __forceinline Node_1400A22D0* Next(Node_1400A22D0* pNext)
    {
        if (pNext->pRight)
        {
            pNext = pNext->pRight;
            while (pNext->pLeft)
                pNext = pNext->pLeft;
        }
        else
        {
            Node_1400A22D0* pUp = pNext->pParent;
            while (pNext == pUp->pRight)
            {
                pNext = pUp;
                pUp = pUp->pParent;
            }
            if (pNext->pRight != pUp)
                pNext = pUp;
        }
        return pNext;
    }
    bool operator!=(const Iterator_1400A22D0& t) const { return pNode != t.pNode; }
    Node_1400A22D0& operator*() const { return *pNode; }
    Node_1400A22D0* operator->() const { return pNode; }
};

typedef unsigned short Entry_1400A5ED0;

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1400A5ED0
{
    Entry_1400A5ED0* pFirst;                // 0x00
    Entry_1400A5ED0* pAssign;               // 0x08
    Entry_1400A5ED0* pLast;                 // 0x10
};

struct Vector_1400A5ED0
{
    Entry_1400A5ED0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Vector_1400A5ED0() : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) {}
    Vector_1400A5ED0(const Vector_1400A5ED0&);
    Gap_1400A5ED0 InsertGap(Entry_1400A5ED0* pPosition, unsigned long long n);   // 0x00000001400A5ED0

    static __forceinline void CopyRange(const Entry_1400A5ED0* pFirst, const Entry_1400A5ED0* pLast, Entry_1400A5ED0* pTo)
    {
        memmove(pTo, pFirst, (pLast - pFirst) * sizeof(Entry_1400A5ED0));
    }
    static __forceinline const Entry_1400A5ED0* CopyCount(const Entry_1400A5ED0* pFirst, unsigned long long n, Entry_1400A5ED0* pTo)
    {
        if (n == 0)
            return pFirst;
        CopyRange(pFirst, pFirst + n, pTo);
        return pFirst + n;
    }
    __forceinline void Append(const Entry_1400A5ED0* pFrom, const Entry_1400A5ED0* pEnd)
    {
        const Gap_1400A5ED0 tGap = InsertGap(pData + nSize, pEnd - pFrom);
        Entry_1400A5ED0* pFirst = tGap.pFirst;
        Entry_1400A5ED0* pAssign = tGap.pAssign;
        const Entry_1400A5ED0* pNext = pFrom;
        unsigned long long nAssign = pAssign - pFirst;
        if (nAssign != 0)
        {
            CopyRange(pFrom, pFrom + nAssign, pFirst);
            pNext = pFrom + nAssign;
        }
        CopyRange(pNext, pEnd, pAssign);
    }
};

struct Map_1400A22D0
{
    Tree_1400A22D0 tTree;                   // 0x00
    inline Iterator_1400A22D0 begin() const { return { tTree.pLeftmost }; }
    inline Iterator_1400A22D0 end() const { return { (Node_1400A22D0*)&tTree }; }
};

// 0x00000001400A22D0
Vector_1400A5ED0 sub_00000001400A22D0(const Map_1400A22D0& tMap, int* pnBytes)
{
    Vector_1400A5ED0 tResult;
    for (const Node_1400A22D0& t : tMap)
    {
        if (!t.bSkip)
        {
            Entry_1400A5ED0 aValues[3] = { (Entry_1400A5ED0)t.nValue22, (Entry_1400A5ED0)t.nValue24, (Entry_1400A5ED0)t.nValue28 };
            tResult.Append(aValues, aValues + 3);
        }
    }
    if (pnBytes)
        *pnBytes = (short)(tResult.nSize * sizeof(Entry_1400A5ED0));
    return tResult;
}
