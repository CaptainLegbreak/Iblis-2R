// iblis: std:c++17
extern "C" void* memmove(void* pDest, const void* pSrc, unsigned long long nSize);

struct Node_1400B6130
{
    Node_1400B6130* pParent;                // 0x00
    Node_1400B6130* pLeft;                  // 0x08
    Node_1400B6130* pRight;                 // 0x10
    char nColor;                            // 0x18
    char unk0x19[7];
    bool bSkip;                             // 0x20
    short nValue22;                         // 0x22
    short nValue24;                         // 0x24
    short unk0x26;
    short nValue28;                         // 0x28
};

struct Tree_1400B6130
{
    Node_1400B6130* pRoot;                  // 0x00
    Node_1400B6130* pLeftmost;              // 0x08
    Node_1400B6130* pRightmost;             // 0x10
};

// Walks the tree in order (the header's rightmost link stops the climb at the end).
struct Iterator_1400B6130
{
    Node_1400B6130* pNode;                  // 0x00

    __forceinline Iterator_1400B6130& operator++()
    {
        pNode = Next(pNode);
        return *this;
    }
    static __forceinline Node_1400B6130* Next(Node_1400B6130* pNext)
    {
        if (pNext->pRight)
        {
            pNext = pNext->pRight;
            while (pNext->pLeft)
                pNext = pNext->pLeft;
        }
        else
        {
            Node_1400B6130* pUp = pNext->pParent;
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
    bool operator!=(const Iterator_1400B6130& t) const { return pNode != t.pNode; }
    Node_1400B6130& operator*() const { return *pNode; }
    Node_1400B6130* operator->() const { return pNode; }
};

typedef unsigned short Entry_1400BCE40;

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1400BCE40
{
    Entry_1400BCE40* pFirst;                // 0x00
    Entry_1400BCE40* pAssign;               // 0x08
    Entry_1400BCE40* pLast;                 // 0x10
};

struct Vector_1400BCE40
{
    Entry_1400BCE40* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Vector_1400BCE40() : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) {}
    Vector_1400BCE40(const Vector_1400BCE40&);
    Gap_1400BCE40 InsertGap(Entry_1400BCE40* pPosition, unsigned long long n);   // 0x00000001400BCE40

    static __forceinline void CopyRange(const Entry_1400BCE40* pFirst, const Entry_1400BCE40* pLast, Entry_1400BCE40* pTo)
    {
        memmove(pTo, pFirst, (pLast - pFirst) * sizeof(Entry_1400BCE40));
    }
    static __forceinline const Entry_1400BCE40* CopyCount(const Entry_1400BCE40* pFirst, unsigned long long n, Entry_1400BCE40* pTo)
    {
        if (n == 0)
            return pFirst;
        CopyRange(pFirst, pFirst + n, pTo);
        return pFirst + n;
    }
    __forceinline void Append(const Entry_1400BCE40* pFrom, const Entry_1400BCE40* pEnd)
    {
        const Gap_1400BCE40 tGap = InsertGap(pData + nSize, pEnd - pFrom);
        Entry_1400BCE40* pFirst = tGap.pFirst;
        Entry_1400BCE40* pAssign = tGap.pAssign;
        const Entry_1400BCE40* pNext = pFrom;
        unsigned long long nAssign = pAssign - pFirst;
        if (nAssign != 0)
        {
            CopyRange(pFrom, pFrom + nAssign, pFirst);
            pNext = pFrom + nAssign;
        }
        CopyRange(pNext, pEnd, pAssign);
    }
};

struct Map_1400B6130
{
    Tree_1400B6130 tTree;                   // 0x00
    inline Iterator_1400B6130 begin() const { return { tTree.pLeftmost }; }
    inline Iterator_1400B6130 end() const { return { (Node_1400B6130*)&tTree }; }
};

// 0x00000001400B6130
Vector_1400BCE40 sub_00000001400B6130(const Map_1400B6130& tMap, int* pnBytes)
{
    Vector_1400BCE40 tResult;
    for (const Node_1400B6130& t : tMap)
    {
        if (!t.bSkip)
        {
            Entry_1400BCE40 aValues[3] = { (Entry_1400BCE40)t.nValue22, (Entry_1400BCE40)t.nValue24, (Entry_1400BCE40)t.nValue28 };
            tResult.Append(aValues, aValues + 3);
        }
    }
    if (pnBytes)
        *pnBytes = (short)(tResult.nSize * sizeof(Entry_1400BCE40));
    return tResult;
}
