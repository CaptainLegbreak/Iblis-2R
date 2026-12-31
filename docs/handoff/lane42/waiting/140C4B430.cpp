// iblis: std:c++17
#include <initializer_list>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Restores the red-black properties of a tree after pNode was inserted red: recolours while the parent and the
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



struct Panel_140603A00;
Panel_140603A00* sub_0000000140603A00(Panel_140603A00* pThis, const char* szName);   // 0x0000000140603A00
// iblis: differs called with two arguments here; the third, the owner, stays in r8 as this constructor was given it
extern char g_00000001416A94A8[];   // 0x00000001416A94A8

struct Panel_140C4B430
{
    void* pVTable;                          // 0x000
    char pad008[0x550];

    Panel_140C4B430(const char* szName)
    {
        sub_0000000140603A00((Panel_140603A00*)this, szName);
        pVTable = g_00000001416A94A8;
    }
};

// A text with room for a few characters of its own.
template <unsigned long long N>
struct String_140C4B430
{
    char* pText;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nCapacity;           // 0x10: the top bit says the text is in the object itself
    char aText[N];                          // 0x18

    String_140C4B430()
    {
        pText = aText;
        nLength = 0;
        nCapacity = (N - 1) | 0x8000000000000000ull;
        *pText = 0;
    }
};

// The same with room for a long text.
struct BigString_140C4B430
{
    char* pText;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nCapacity;           // 0x10: the top bit says the text is in the object itself
    char aText[0x30C];                      // 0x18

    BigString_140C4B430()
    {
        pText = aText;
        nLength = 0;
        *pText = 0;
        nCapacity = 0x30B | 0x8000000000000000ull;
    }
};

struct Pair_140C4B430
{
    int nKey;                               // 0x00
    char cValue;                            // 0x04

    Pair_140C4B430(int nKey, char cValue) : nKey(nKey), cValue(cValue) {}
};
struct Node_140C4B430 : RBNode_1400A60F0
{
    Pair_140C4B430 tPair;                   // 0x20
};
struct Position_140C4C880
{
    RBNode_1400A60F0* pParent;              // 0x00
    RBNode_1400A60F0** ppLink;              // 0x08

    Position_140C4C880(RBNode_1400A60F0* p, RBNode_1400A60F0** pp) : pParent(p), ppLink(pp) {}
};
struct Tree_140C4C880
{
    RBNode_1400A60F0 tHeader;               // 0x00: the root, the first node and the last node
    unsigned long long nSize;               // 0x20

    Position_140C4C880 FindHintPosition(RBNode_1400A60F0* pHint, const int& nKey);   // 0x0000000140C4C880

    Tree_140C4C880(std::initializer_list<Pair_140C4B430> tList)
    {
        tHeader.pParent = nullptr;
        tHeader.pLeft = &tHeader;
        tHeader.pRight = &tHeader;
        tHeader.bBlack = false;
        nSize = 0;
        for (const Pair_140C4B430* pFirst = tList.begin(), *pLast = tList.end(); pFirst != pLast; ++pFirst)
            Insert(*pFirst);
    }
    __forceinline void Insert(const Pair_140C4B430& tPair)
    {
        const Position_140C4C880 tAt = FindHintPosition(&tHeader, tPair.nKey);
        if (tAt.ppLink)
            InsertAt(tAt.pParent, tAt.ppLink, tPair);
    }
    __forceinline void InsertAt(RBNode_1400A60F0* const& pParentIn, RBNode_1400A60F0** ppLink, const Pair_140C4B430& tPair)
    {
        Node_140C4B430* const pNew = (Node_140C4B430*)sub_0000000140B3AC60()->Allocate(sizeof(Node_140C4B430), 0x10);
        RBNode_1400A60F0* const pParent = pParentIn;
        pNew->tPair = tPair;
        ++nSize;
        pNew->pParent = pParent;
        pNew->pLeft = nullptr;
        pNew->pRight = nullptr;
        pNew->bBlack = false;
        if (pParent == &tHeader)
        {
            tHeader.pParent = pNew;
            tHeader.pLeft = pNew;
            tHeader.pRight = pNew;
        }
        else
        {
            *ppLink = pNew;
            if (pParent == tHeader.pLeft && ppLink == &pParent->pLeft)
                tHeader.pLeft = pNew;
            if (pParent == tHeader.pRight && ppLink == &pParent->pRight)
                tHeader.pRight = pNew;
        }
        sub_00000001400A60F0(&tHeader.pParent, pNew);
    }
};

struct Panel2_140C4B430 : Panel_140C4B430
{
    unsigned char n558;                     // 0x558
    void* p560;                             // 0x560
    void* p568;                             // 0x568
    void* p570;                             // 0x570
    void* p578;                             // 0x578
    void* p580;                             // 0x580
    void* p588;                             // 0x588
    String_140C4B430<16> s590;              // 0x590
    String_140C4B430<16> s5B8;              // 0x5B8
    String_140C4B430<16> s5E0;              // 0x5E0
    BigString_140C4B430 s608;               // 0x608
    Tree_140C4C880 tLetters;                // 0x930

    Panel2_140C4B430(const char* szName);
};

// Builds the panel: the base part, four empty texts and the table that names a letter for each number.
// 0x0000000140C4B430
Panel2_140C4B430::Panel2_140C4B430(const char* szName)
    : Panel_140C4B430(szName), n558(3), p560(nullptr), p568(nullptr), p570(nullptr), p578(nullptr), p580(nullptr),
      p588(nullptr), tLetters({Pair_140C4B430(0, 'a'), Pair_140C4B430(1, 's'), Pair_140C4B430(2, 'n'), Pair_140C4B430(3, 'p'),
               Pair_140C4B430(4, 'b'), Pair_140C4B430(5, 'd'), Pair_140C4B430(6, 'i'), Pair_140C4B430(7, 'w')})
{
}
