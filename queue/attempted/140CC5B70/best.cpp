#include <iso646.h>
// The tree's insert-position search with a hint: the parent and the link for a new key, or the existing node and null.
extern "C" int __cdecl memcmp(const void* pA, const void* pB, unsigned long long nSize);
#pragma intrinsic(memcmp)

struct Key_140CC5FF0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

// The order of two texts by their bytes, then the shorter one first.
__forceinline int Compare_140CC5B70(const Key_140CC5FF0& a, const Key_140CC5FF0& b)
{
    const unsigned long long nLength = b.nSize < a.nSize ? b.nSize : a.nSize;
    if (nLength)
    {
        const int nResult = memcmp(a.pData, b.pData, nLength);
        if (nResult)
            return nResult;
    }
    return (int)a.nSize - (int)b.nSize;
}
__forceinline int CompareWith(const Key_140CC5FF0& a, const char* pB, long long nB)
{
    const unsigned long long nLength = nB < a.nSize ? nB : a.nSize;
    if (nLength)
    {
        const int nResult = memcmp(a.pData, pB, nLength);
        if (nResult)
            return nResult;
    }
    return (int)a.nSize - (int)nB;
}

struct View_140CC5B70
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    View_140CC5B70(const Key_140CC5FF0& k) : pData(k.pData), nSize(k.nSize) {}
    __forceinline int Behind(const Key_140CC5FF0& a) const { return CompareWith(a, pData, nSize); }
    __forceinline int CompareTo(const Key_140CC5FF0& b) const { return CompareWith(*(const Key_140CC5FF0*)this, b.pData, b.nSize); }
    __forceinline int compare(const View_140CC5B70& o) const { return CompareWith(*(const Key_140CC5FF0*)this, o.pData, o.nSize); }
};
__forceinline bool LessV(const Key_140CC5FF0& a, const Key_140CC5FF0& b) { return View_140CC5B70(a).compare(View_140CC5B70(b)) < 0; }
__forceinline bool LessW(const Key_140CC5FF0& a, const Key_140CC5FF0& b) { return Compare_140CC5B70(a, b) < 0; }
__forceinline bool LessU(const Key_140CC5FF0& a, const Key_140CC5FF0& b) { return Compare_140CC5B70(a, b) < 0; }
__forceinline bool Less(const Key_140CC5FF0& a, const Key_140CC5FF0& b) { return Compare_140CC5B70(a, b) < 0; }

struct TreeNode_1400A00B0
{
    TreeNode_1400A00B0* pParent;            // 0x00
    TreeNode_1400A00B0* pLeft;              // 0x08
    TreeNode_1400A00B0* pRight;             // 0x10
    bool bIsNil;                            // 0x18
};

struct TreeNode_140CC5B70 : TreeNode_1400A00B0
{
    Key_140CC5FF0 tKey;                     // 0x20
};

struct Position_140CC5B70
{
    TreeNode_1400A00B0* pParent;            // 0x00
    TreeNode_1400A00B0** ppLink;            // 0x08

    Position_140CC5B70(TreeNode_1400A00B0* pParent_, TreeNode_1400A00B0** ppLink_) : pParent(pParent_), ppLink(ppLink_) {}
 
};

struct Iterator_140CC5B70
{
    TreeNode_1400A00B0* pNode;              // 0x00
};

struct Registry_140CC5FF0
{
    Position_140CC5B70 FindInsertPos(const Key_140CC5FF0& tKey);   // 0x0000000140CC5FF0
    // iblis: differs its place type is this unit's own, with the same two members
};

struct Tree_140CC5B70
{
    TreeNode_1400A00B0 tHeader;             // 0x00  parent: the root, left: the first node, right: the last node
    unsigned long long nSize;               // 0x20

    Position_140CC5B70 FindHintPosition(Iterator_140CC5B70 tHint, const Key_140CC5FF0& tKey);
};

extern Tree_140CC5B70 g_0000000141C349D8;   // 0x0000000141C349D8
// iblis: differs the whole tree with its header and count; other units name the part they use

// 0x00000001400A00B0
static __declspec(noinline) TreeNode_1400A00B0* sub_00000001400A00B0(TreeNode_1400A00B0* pNode)
{
    TreeNode_1400A00B0* pResult;
    if (!pNode->bIsNil and pNode->pParent->pParent == pNode)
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

__forceinline TreeNode_1400A00B0* Next_140CC5B70(TreeNode_1400A00B0* pNode)
{
    if (pNode->pRight)
    {
        pNode = pNode->pRight;
        while (pNode->pLeft)
            pNode = pNode->pLeft;
    }
    else
    {
        TreeNode_1400A00B0* pUp = pNode->pParent;
        while (pNode == pUp->pRight)
        {
            pNode = pUp;
            pUp = pUp->pParent;
        }
        if (pNode->pRight != pUp)
            pNode = pUp;
    }
    return pNode;
}

inline const Key_140CC5FF0& Key_140CC5B70(const TreeNode_1400A00B0* pNode)
{
    return static_cast<const TreeNode_140CC5B70*>(pNode)->tKey;
}

#define POS(a,b) Position_140CC5B70(a, b)
// 0x0000000140CC5B70
Position_140CC5B70 Tree_140CC5B70::FindHintPosition(Iterator_140CC5B70 tHint, const Key_140CC5FF0& tKey)
{
    TreeNode_1400A00B0* const pHint = tHint.pNode;
    if (g_0000000141C349D8.nSize == 0)
        return POS(&g_0000000141C349D8.tHeader, &g_0000000141C349D8.tHeader.pLeft);
    if (pHint == g_0000000141C349D8.tHeader.pLeft)
    {
        if (LessV(tKey, Key_140CC5B70(pHint)))
            return POS(g_0000000141C349D8.tHeader.pLeft, &g_0000000141C349D8.tHeader.pLeft->pLeft);
    }
    else if (pHint == &g_0000000141C349D8.tHeader)
    {
        if (Less(Key_140CC5B70(g_0000000141C349D8.tHeader.pRight), tKey))
            return POS(g_0000000141C349D8.tHeader.pRight, &g_0000000141C349D8.tHeader.pRight->pRight);
    }
    else if (LessW(tKey, Key_140CC5B70(pHint)))
    {
        TreeNode_1400A00B0* pPrevious = sub_00000001400A00B0(pHint);
        if (Less(Key_140CC5B70(pPrevious), tKey))
        {
            if (!pPrevious->pRight)
                return POS(pPrevious, &pPrevious->pRight);
            return POS(pHint, &pHint->pLeft);
        }
    }
    else if (LessU(Key_140CC5B70(pHint), tKey))
    {
        TreeNode_1400A00B0* pNext = Next_140CC5B70(pHint);
        if (pNext == &g_0000000141C349D8.tHeader or  Less(tKey, Key_140CC5B70(pNext)))
        {
            if (!pHint->pRight)
                return POS(pHint, &pHint->pRight);
            return POS(pNext, &pNext->pLeft);
        }
    }
    return ((Registry_140CC5FF0*)nullptr)->FindInsertPos(tKey);
}
