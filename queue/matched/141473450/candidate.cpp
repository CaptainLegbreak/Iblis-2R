// iblis: std:c++17
#include <atomic>
struct IAllocator_415AEB00;
struct IAllocator_415AEB00VTable
{
    void (*pReserved[4])();
    void (*pfFree)(IAllocator_415AEB00*, void*);           // +0x20
};
struct IAllocator_415AEB00
{
    const IAllocator_415AEB00VTable* pVTable;
};
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140B3AC60

extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)
__forceinline unsigned long long Length(const char* sz) { return *sz ? strlen(sz) : 0; }
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_1400357E0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;           // the top bit: the characters are in the local buffer
    char aBuffer[16];                           // 0x18

    __forceinline String_1400357E0() : nSize(0)
    {
        pData = aBuffer;
        nCapacity = 15;
        bNotOwned = 1;
        *pData = 0;
    }
     __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            void* const pAllocation = pData;
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
    __forceinline String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    __forceinline String_1400357E0(const char* sz) { sub_000000014005CDB0(this, sz, Length(sz)); }
    __forceinline String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
    __forceinline String_1400357E0(String_1400357E0&& other)
    {
        if (!other.bNotOwned)
        {
            pData = other.pData;
            bNotOwned = 0;
            nSize = other.nSize;
            nCapacity = other.nCapacity;
            other.pData = other.aBuffer;
            other.nSize = 0;
            other.nCapacity = 15;
            other.bNotOwned = 1;
            other.pData[0] = 0;
        }
        else
            sub_000000014005CDB0(this, other.pData, other.nSize);
    }
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};
struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
__forceinline void Move(String_1400357E0& t, const String_1400357E0& tFrom) { reinterpret_cast<String_14007A040&>(t).MoveFrom(reinterpret_cast<String_14007A040&>(const_cast<String_1400357E0&>(tFrom))); }
struct IRefCount
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<int> nUses;                     // 0x08
    std::atomic<int> nWeaks;                    // 0x0c

    // Takes a use, unless the last one is gone.
    __forceinline bool Lock()
    {
        int n = nUses.load();
        while (n != 0)
            if (nUses.compare_exchange_weak(n, n + 1))
                return true;
        return false;
    }
};
struct Sampler;
struct SamplerPtr
{
    Sampler* pObject;                           // 0x00
    IRefCount* pRep;                            // 0x08

    __forceinline SamplerPtr() : pObject(nullptr), pRep(nullptr) {}
    __forceinline SamplerPtr(const SamplerPtr& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep && !pRep->Lock())
            pObject = nullptr;
    }
};
struct Allocator_141472600
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
__forceinline Allocator_141472600* GetAllocator() { return reinterpret_cast<Allocator_141472600*>(FOG_GetAllocator()); }
// Whose messages: the service and the name.
struct Key
{
    String_1400357E0 tService;                  // 0x00
    String_1400357E0 tName;                     // 0x28

    __forceinline Key(const Key& t) : tService(t.tService), tName(t.tName) {}
};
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

struct TreeNode_1400A00B0;
TreeNode_1400A00B0* sub_00000001400A00B0(TreeNode_1400A00B0* pNode);   // 0x00000001400A00B0
struct Less_141473860;
struct Key_141473860;
bool sub_0000000141473790(const Less_141473860* pLess, const Key_141473860* pA, const Key_141473860* pB);   // 0x0000000141473790
struct Node_141473450
{
    Node_141473450* pParent;                    // 0x00
    Node_141473450* pLeft;                      // 0x08
    Node_141473450* pRight;                     // 0x10
    bool bBlack;                                // 0x18
    Key tKey;                                   // 0x20
    SamplerPtr t;                               // 0x70
};
// The samplers by the messages they are for.
struct Samplers
{
    Node_141473450* pRoot;                      // 0x00
    Node_141473450* pFirst;                     // 0x08
    Node_141473450* pLast;                      // 0x10
    bool bBlack;                                // 0x18
    unsigned long long nCount;                  // 0x20

    __forceinline Node_141473450* End() { return reinterpret_cast<Node_141473450*>(this); }
    __forceinline bool Less(const Key& a, const Key& b) { return sub_0000000141473790(reinterpret_cast<const Less_141473860*>(this), reinterpret_cast<const Key_141473860*>(&a), reinterpret_cast<const Key_141473860*>(&b)); }
    struct Place
    {
        Node_141473450* pNode;
        Node_141473450** ppLink;
    };
    __forceinline Place FindPlace(const Key& tKey)
    {
        Node_141473450* pParent = End();
        Node_141473450* p = pRoot;
        bool bLess = true;
        while (p)
        {
            pParent = p;
            bLess = Less(tKey, p->tKey);
            p = bLess ? p->pLeft : p->pRight;
        }
        if (!bLess)
        {
            if (Less(pParent->tKey, tKey))
                return { pParent, &pParent->pRight };
            return { pParent, nullptr };
        }
        if (pParent == pFirst)
            return { pParent, &pParent->pLeft };
        Node_141473450* const pBefore = reinterpret_cast<Node_141473450*>(sub_00000001400A00B0(reinterpret_cast<TreeNode_1400A00B0*>(pParent)));
        if (Less(pBefore->tKey, tKey))
            return { pParent, &pParent->pLeft };
        return { pBefore, nullptr };
    }
    __forceinline void Link(Node_141473450* pParent, Node_141473450** ppLink, Node_141473450* pNode)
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
    __forceinline Node_141473450* FindOrAdd(const Key& tKey)
    {
        const Place tPlace = FindPlace(tKey);
        if (!tPlace.ppLink)
            return tPlace.pNode;
        Node_141473450* const pNode = static_cast<Node_141473450*>(GetAllocator()->Allocate(sizeof(Node_141473450), 0x10));
        pNode->tKey.Key::Key(tKey);
        pNode->t.SamplerPtr::SamplerPtr();
        Link(tPlace.pNode, tPlace.ppLink, pNode);
        return pNode;
    }
    SamplerPtr& operator[](const Key& tKey);
};
// 0x0000000141473450
SamplerPtr& Samplers::operator[](const Key& tKey)
{
    return FindOrAdd(tKey)->t;
}
