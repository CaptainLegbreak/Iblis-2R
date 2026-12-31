#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Both defined here (static, not inlined) so the compiler knows which registers they keep, as LTCG did.
// Restores the red-black properties of a tree after pNode was inserted red: recolours while the parent && the
// uncle are red, otherwise rotates around the grandparent; the root ends black.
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

// 0x00000001400A60F0
static __declspec(noinline) void sub_00000001400A60F0(RBNode_1400A60F0** ppRoot, RBNode_1400A60F0* pNode)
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

struct TreeNode_1400A00B0
{
    TreeNode_1400A00B0* pParent;
    TreeNode_1400A00B0* pLeft;
    TreeNode_1400A00B0* pRight;
    char bIsNil;
};

// Steps a tree iterator back to the previous node.
// 0x00000001400A00B0
static __declspec(noinline) TreeNode_1400A00B0* sub_00000001400A00B0(TreeNode_1400A00B0* pNode)
{
    TreeNode_1400A00B0* pResult;
    if (!pNode->bIsNil && pNode->pParent->pParent == pNode)
    {
        pResult = pNode->pRight;
    }
    else if (pNode->pLeft)
    {
        pResult = pNode->pLeft;
        while (pResult->pRight)
            pResult = pResult->pRight;
    }
    else
    {
        while (pNode == (pResult = pNode->pParent)->pLeft)
            pNode = pResult;
    }
    return pResult;
}

extern "C" void* memcpy(void*, const void*, unsigned long long);
struct Array_1400E8220;
void sub_0000000140121390(Array_1400E8220* pArray, unsigned long long nSize);   // 0x0000000140121390
struct Array_1400E8220
{
    char* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Array_1400E8220() : pData(nullptr), nCount(0), nCapacity(0), bNotOwned(0) {}
    __forceinline explicit Array_1400E8220(unsigned long long nSize) : pData(nullptr), nCount(0), nCapacity(0), bNotOwned(0) { sub_0000000140121390(this, nSize); }
    __forceinline ~Array_1400E8220()
    {
        if (!bNotOwned)
            sub_0000000140B3AC60()->Free(pData);
    }
};
struct Array_1404AA120;
void sub_00000001404AA120(Array_1404AA120* pFrom, Array_1404AA120* pTo);   // 0x00000001404AA120
struct sub_00000001409A2A10Strc;
void sub_00000001409EC130(sub_00000001409A2A10Strc* pDevice, unsigned int nResult);   // 0x00000001409EC130

template<class K, class V> struct NodeOf
{
    NodeOf* pParent;                        // 0x00
    NodeOf* pLeft;                          // 0x08
    NodeOf* pRight;                         // 0x10
    bool bBlack;                            // 0x18
    K tKey;                                 // 0x20
    V tValue;
};
template<class K, class V> struct MapOf
{
    typedef NodeOf<K, V> Node;
    // A node's key and value: the value starts as zero.
    struct Pair
    {
        K first;
        V second;

        Pair(const K& tKey) : first(tKey) { new (&second) V(); }
    };

    Node* pRoot;                            // 0x00
    Node* pLeftmost;                        // 0x08
    Node* pRightmost;                       // 0x10
    void* p18;                              // 0x18
    unsigned long long nSize;               // 0x20

    __forceinline Node** FindLink(const K tKey, Node*& pParentOut, Node*& pFound)
    {
        Node* pParent = (Node*)this;
        Node* pAt = pRoot;
        bool bLess = true;
        while (pAt)
        {
            pParent = pAt;
            bLess = tKey < pAt->tKey;
            pAt = bLess ? pAt->pLeft : pAt->pRight;
        }
        pParentOut = pParent;
        if (bLess)
        {
            if (pParent == pLeftmost)
            {
                pFound = pParent;
                return &pParent->pLeft;
            }
            Node* const pBefore = (Node*)sub_00000001400A00B0((TreeNode_1400A00B0*)pParent);
            if (pBefore->tKey < tKey)
            {
                pFound = pParent;
                return &pParent->pLeft;
            }
            pFound = pBefore;
            return nullptr;
        }
        if (pParent->tKey < tKey)
        {
            pFound = pParent;
            return &pParent->pRight;
        }
        pFound = pParent;
        return nullptr;
    }
    __forceinline Node* InsertAt(Node** ppLink, Node* const& pParentIn, const K& tKey)
    {
        if (ppLink)
        {
            Node* const pNew = (Node*)sub_0000000140B3AC60()->Alloc(sizeof(Node), 0x10);
            Node* const pParent = pParentIn;
            new (&pNew->tKey) Pair(tKey);
            ++nSize;
            pNew->pParent = pParent;
            pNew->pLeft = nullptr;
            pNew->pRight = nullptr;
            pNew->bBlack = false;
            if (pParent == (Node*)this)
            {
                pRoot = pNew;
                pLeftmost = pNew;
                pRightmost = pNew;
            }
            else
            {
                *ppLink = pNew;
                if (pParent == pLeftmost && ppLink == &pParent->pLeft)
                    pLeftmost = pNew;
                if (pParent == pRightmost && ppLink == &pParent->pRight)
                    pRightmost = pNew;
            }
            sub_00000001400A60F0((RBNode_1400A60F0**)this, (RBNode_1400A60F0*)pNew);
            return pNew;
        }
        return pParentIn;
    }
    __forceinline V& operator[](const K& tKey)
    {
        Node* pParent;
        Node* pFound;
        Node** const ppLink = FindLink(tKey, pParent, pFound);
        if (ppLink)
            pFound = InsertAt(ppLink, pParent, tKey);
        return pFound->tValue;
    }
};
struct Key_1409ED6E0
{
    unsigned long long an[16];

    Key_1409ED6E0() {}
};
typedef NodeOf<Key_1409ED6E0, Array_1400E8220> KeyNode;
struct Place_1409ED6E0
{
    KeyNode* pNode;                         // 0x00: the node to hang a new one on, or the one that has the key
    KeyNode** ppLink;                       // 0x08: null when the key is there
};
struct KeyMap : MapOf<Key_1409ED6E0, Array_1400E8220>
{
    Place_1409ED6E0 sub_00000001409ED6E0(const Key_1409ED6E0& tKey);   // 0x00000001409ED6E0
    __forceinline Array_1400E8220& operator[](const Key_1409ED6E0& tKey)
    {
        const Place_1409ED6E0 tPlace = sub_00000001409ED6E0(tKey);
        if (tPlace.ppLink)
        {
            KeyNode* const pNew = InsertAt(tPlace.ppLink, tPlace.pNode, tKey);
            return pNew->tValue;
        }
        return tPlace.pNode->tValue;
    }
};
struct Blob_1409ECF40
{
    const void* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
// The head of a block of data: the size of a part and where it starts, counted from the field itself.
struct Head_1409ECF40
{
    char unk0x00[0x30];
    unsigned int nPartSize;                 // 0x30
    int nPartOffset;                        // 0x34

    const void* Part() const
    {
        const int* const pOffset = &nPartOffset;
        return (const char*)pOffset + *pOffset;
    }
};
struct Source_1409ECF40
{
    void* p00;                              // 0x00
    const Head_1409ECF40* pFirst;           // 0x08
    unsigned int nFirst;                    // 0x10
    const void* pSecond;                    // 0x18
    unsigned int nSecond;                   // 0x20
};
struct Cache_1409ECF40
{
    char unk0x000[0xA0];
    unsigned int (*pfnIds)(unsigned int nType, const Blob_1409ECF40* pBlob, unsigned long long* pA, unsigned long long* pB);   // 0x0A0
    unsigned int (*pfnKey)(unsigned int nType, const Blob_1409ECF40* pBlob, Key_1409ED6E0* pKey);   // 0x0A8
    char unk0x0B0[0xC8 - 0xB0];
    MapOf<unsigned long long, Array_1400E8220> tData;   // 0x0C8
    MapOf<unsigned long long, unsigned long long> tIds;   // 0x0F0
    KeyMap tKeys;                           // 0x118
    char aErrors[0x1D8 - 0x140];            // 0x140
    void* p1D8;                             // 0x1D8

    // Remembers a call's error code.
    __forceinline void Check(unsigned int nResult)
    {
        if ((nResult & 0xFFF00000) == 0xBAD00000)
            sub_00000001409EC130((sub_00000001409A2A10Strc*)aErrors, nResult);
    }

    void sub_00000001409ECF40(const Source_1409ECF40* pSource);
};
// Keeps a copy of a source's two blocks of data: the first under the first of its two ids, with the second id leading to it, and
// the second one, if there is one, under its long key.
// 0x00000001409ECF40
void Cache_1409ECF40::sub_00000001409ECF40(const Source_1409ECF40* pSource)
{
    if (!p1D8)
        return;
    unsigned long long nA, nB;
    Blob_1409ECF40 tBlob;
    tBlob.pData = pSource->pFirst->Part();
    tBlob.nSize = pSource->pFirst->nPartSize;
    Check(pfnIds(0x209, &tBlob, &nA, &nB));
    Array_1400E8220 tFirst(pSource->nFirst);
    memcpy(tFirst.pData, pSource->pFirst, pSource->nFirst);
    sub_00000001404AA120((Array_1404AA120*)&tData[nA], (Array_1404AA120*)&tFirst);
    tIds[nB] = nA;
    if (pSource->nSecond)
    {
        Array_1400E8220 tSecond(pSource->nSecond);
        memcpy(tSecond.pData, pSource->pSecond, pSource->nSecond);
        __declspec(align(16)) Key_1409ED6E0 tKey;
        Check(pfnKey(0x209, &tBlob, &tKey));
        sub_00000001404AA120((Array_1404AA120*)&tKeys[tKey], (Array_1404AA120*)&tSecond);
    }
}
