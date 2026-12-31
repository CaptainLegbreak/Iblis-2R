// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Both defined here (static, not inlined) so the compiler knows which registers they keep, as LTCG did.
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


#include <string.h>
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_14009FF10;
String_14009FF10* sub_000000014009FF10(String_14009FF10* pThis, unsigned long long nPos, unsigned long long nCount, const char* pSrc, unsigned long long nSrc);   // 0x000000014009FF10
void* sub_0000000140084AD0(void* pThis, const char* szFormat, ...);   // 0x0000000140084AD0
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    __forceinline String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    // The first n characters of a text, for a text that fits into the local buffer.
    __forceinline String_1400357E0(const char* pText, unsigned long long nLength, int)
    {
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        for (const char *pEnd = pText + nLength, *pAt = pText; pAt != pEnd; ++pAt)
            aBuffer[pAt - pText] = *pAt;
        pData[nLength] = 0;
        nSize = nLength;
    }
    __forceinline ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* const pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    template<class... A> __forceinline void Format(const char* szFormat, A... a) { sub_0000000140084AD0(this, szFormat, a...); }
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    __forceinline void Assign(const String_1400357E0& t) { assign(t.pData, t.nSize); }
    __forceinline void Replace(unsigned long long nPos, unsigned long long nCount, const String_1400357E0& t) { sub_000000014009FF10((String_14009FF10*)this, nPos, nCount, t.pData, t.nSize); }
    __forceinline int Compare(const char* szText) const
    {
        const unsigned long long nLength = *szText ? strlen(szText) : 0;
        const unsigned long long nCommon = nLength < nSize ? nLength : nSize;
        // non-original: this empty loop only steers the compiler; without it the registers of the caller are others.
        for (int nOnce = 1; nOnce; --nOnce) {}
        int nResult = nCommon ? memcmp(pData, szText, nCommon) : 0;
        if (nResult == 0)
            nResult = (int)(nSize - nLength);
        return nResult;
    }
};
struct Node_140C4C540
{
    Node_140C4C540* pParent;                // 0x00
    Node_140C4C540* pLeft;                  // 0x08
    Node_140C4C540* pRight;                 // 0x10
    bool bBlack;                            // 0x18
    char pad19[7];
    int nKey;                               // 0x20
    char cValue;                            // 0x24
};
struct Map_140C4C540
{
    Node_140C4C540* pRoot;                  // 0x00
    Node_140C4C540* pLeftmost;              // 0x08
    Node_140C4C540* pRightmost;             // 0x10
    unsigned long long nUnknown18;
    unsigned long long nCount;              // 0x20

    __forceinline char& operator[](const int& nKey);
};
struct TextBox_140C4C540
{
    virtual void Slot0();
    virtual void OnTextChanged();           // +0x08
    char pad008[0x100];
    String_1400357E0 sText;                 // 0x108

    __forceinline String_1400357E0 GetText() const { return String_1400357E0(sText.pData, sText.nSize); }
};
struct Unit
{
    int nType;                              // 0x00
    int nClassId;                           // 0x04
};
extern int g_PlayerIndex;               // 0x0000000141DD2314
Unit* sub_000000014006B290(unsigned int nId);        // 0x000000014006B290
struct Panel_140C4C540
{
    char pad000[0x558];
    unsigned char nMode;                    // 0x558
    char pad559[0x580 - 0x559];
    TextBox_140C4C540* pTextBox;            // 0x580
    char pad588[0x608 - 0x588];
    String_1400357E0 sName;                 // 0x608
    char pad630[0x930 - 0x630];
    Map_140C4C540 tMarks;                   // 0x930

    void sub_0000000140C4C540();
};
inline bool Less(const int& a, const int& b) { return a < b; }

// Finds the link that a new key hangs on, and its parent. Returns null when the key is there already: pFound is its node.
__forceinline Node_140C4C540** FindLink(Map_140C4C540* pTree, const int& tKey, Node_140C4C540*& pParentOut, Node_140C4C540*& pFound)
{
    Node_140C4C540* pParent = (Node_140C4C540*)pTree;
    Node_140C4C540* pAt = pTree->pRoot;
    bool bLess = true;
    while (pAt)
    {
        pParent = pAt;
        bLess = Less(tKey, pAt->nKey);
        pAt = bLess ? pAt->pLeft : pAt->pRight;
    }
    pParentOut = pParent;
    if (bLess)
    {
        if (pParent == pTree->pLeftmost)
        {
            pFound = pParent;
            return &pParent->pLeft;
        }
        Node_140C4C540* const pBefore = (Node_140C4C540*)sub_00000001400A00B0((TreeNode_1400A00B0*)pParent);
        if (Less(pBefore->nKey, tKey))
        {
            pFound = pParent;
            return &pParent->pLeft;
        }
        pFound = pBefore;
        return nullptr;
    }
    if (Less(pParent->nKey, tKey))
    {
        pFound = pParent;
        return &pParent->pRight;
    }
    pFound = pParent;
    return nullptr;
}

// Makes the new node and hangs it on its link.
__forceinline Node_140C4C540* InsertAt(Map_140C4C540* pTree, Node_140C4C540** ppLink, Node_140C4C540* pParent, const int& nKey)
{
    Node_140C4C540* pNew = (Node_140C4C540*)sub_0000000140B3AC60()->Allocate(sizeof(Node_140C4C540), 0x10);
    pNew->nKey = nKey;
    pNew->cValue = 0;
    ++pTree->nCount;
    pNew->pParent = pParent;
    pNew->pLeft = nullptr;
    pNew->pRight = nullptr;
    pNew->bBlack = false;
    if (pParent == (Node_140C4C540*)pTree)
    {
        pTree->pRoot = pNew;
        pTree->pLeftmost = pNew;
        pTree->pRightmost = pNew;
    }
    else
    {
        *ppLink = pNew;
        if (pParent == pTree->pLeftmost && ppLink == &pParent->pLeft)
            pTree->pLeftmost = pNew;
        if (pParent == pTree->pRightmost && ppLink == &pParent->pRight)
            pTree->pRightmost = pNew;
    }
    sub_00000001400A60F0((RBNode_1400A60F0**)pTree, (RBNode_1400A60F0*)pNew);
    return pNew;
}

char& Map_140C4C540::operator[](const int& nKey)
{
    Node_140C4C540* pParent;
    Node_140C4C540* pFound;
    Node_140C4C540** const ppLink = FindLink(this, nKey, pParent, pFound);
    Node_140C4C540* const p = ppLink ? InsertAt(this, ppLink, pParent, nKey) : pFound;
    return p->cValue;
}

// Fills the name from the text box, with its last character replaced by the mark of the player's class, and puts it back into
// the box when the two differ.
// 0x0000000140C4C540
void Panel_140C4C540::sub_0000000140C4C540()
{
    if (!pTextBox || nMode == 2)
        return;
    Unit* const pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (!pPlayer)
        return;
    sName.Format("%s", pTextBox->GetText().pData);
    const int nClassId = pPlayer->nClassId;
    {
        const char cMark = tMarks[nClassId];
        const String_1400357E0 sMark(&cMark, 1, 0);
        sName.Replace(sName.nSize - 1, 1, sMark);
    }
    if (sName.Compare(pTextBox->GetText().pData) != 0)
    {
        pTextBox->sText.Assign(sName);
        pTextBox->OnTextChanged();
    }
}
