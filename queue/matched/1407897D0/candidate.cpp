#include <new>
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
extern const char g_00000001416695D0[];   // 0x00000001416695D0
unsigned int sub_00000001407762A0(const void* key, unsigned int len, unsigned int seed);   // 0x00000001407762A0

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;
};
void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780

static __forceinline void Release_14077EC70(Shared_00000001405A5060* pShared)
{
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pShared, 0);
        else
            sub_0000000140771F10(pShared, 0);
    }
}

struct Node_7EF8F0;
struct NodeRef_14077EC70
{
    Node_7EF8F0* pNode;
    NodeRef_14077EC70(Node_7EF8F0* pNodeIn) : pNode(pNodeIn) { if (pNode) _InterlockedIncrement(&((Shared_00000001405A5060*)pNode)->nRefs); }
    NodeRef_14077EC70(const NodeRef_14077EC70& other) : pNode(other.pNode) { if (pNode) _InterlockedIncrement(&((Shared_00000001405A5060*)pNode)->nRefs); }
    ~NodeRef_14077EC70() { Release_14077EC70((Shared_00000001405A5060*)pNode); }
};
void sub_000000014077EC70(Node_7EF8F0* pNode, NodeRef_14077EC70 tParent);   // 0x000000014077EC70

// A shared string; the length's top bit clear says the text is not inside.
struct String_1407897D0
{
    void* pVtbl;                            // 0x00
    long volatile nRefs;                    // 0x08
    int nUnk0C;                             // 0x0C
    unsigned int nLength : 30;              // 0x10
    unsigned int nFlag30 : 1;
    unsigned int bHeap : 1;
    bool IsHeap() const { return ((const int*)this)[4] < 0; }
    char unk0x14[0x0C];                     // 0x14
    char aText[1];                          // 0x20
};
struct StringRef_1407897D0
{
    String_1407897D0* pString;

    StringRef_1407897D0(const StringRef_1407897D0& other) : pString(other.pString) { if (pString) _InterlockedIncrement(&pString->nRefs); }
    unsigned int Length() const { return pString ? pString->nLength : 0; }
    const char* Text() const
    {
        if (!pString)
            return nullptr;
        const char* pText = pString->aText;
        if (((const int*)pString)[4] < 0)
            pText = *(const char* const*)pText;
        return pText;
    }
};

struct NodeBase_1407897D0
{
    const void* pVtbl;                      // 0x00
    long volatile nRefs;                    // 0x08
    int nUnk0C;                             // 0x0C
    Shared_00000001405A5060* pPrevious;     // 0x10
    Shared_00000001405A5060* pNext;         // 0x18

    NodeBase_1407897D0()
    {
        nRefs = 0;
        nUnk0C = 0;
        pPrevious = nullptr;
        pNext = nullptr;
        pVtbl = g_00000001416695D0;
    }
};
struct Node_1407897D0 : NodeBase_1407897D0
{
    StringRef_1407897D0 tKey;               // 0x20
    unsigned int nHash;                     // 0x28
    StringRef_1407897D0 tValue;             // 0x30

    Node_1407897D0(const StringRef_1407897D0& tKeyIn, unsigned int nHashIn, const StringRef_1407897D0& tValueIn)
        : NodeBase_1407897D0(), tKey(tKeyIn), nHash(nHashIn), tValue(tValueIn)
    {
    }
};
struct Map_1407897D0
{
    unsigned int nBuckets;                  // 0x00
    SharedRef_00000001405A5060* pBuckets;   // 0x08
    unsigned int nFirst;                    // 0x10
    int nCount;                             // 0x14
};

// Adds a string pair to the map and returns its value's place; null when there is no memory for the node.
// 0x00000001407897D0
StringRef_1407897D0* sub_00000001407897D0(Map_1407897D0* pMap, const StringRef_1407897D0& tKey, const StringRef_1407897D0& tValue)
{
    unsigned int nLength;
    const char* pText;
    if (String_1407897D0* pString = tKey.pString)
    {
        nLength = *(const volatile unsigned int*)((const char*)pString + 0x10) & 0x3FFFFFFF;   // non-original: volatile keeps this read apart from the flag's
        pText = pString->aText;
        if (pString->IsHeap())
            pText = *(const char* const*)pText;
    }
    else
    {
        nLength = 0;
        pText = nullptr;
    }
    unsigned int nHash = sub_00000001407762A0(pText, nLength, nLength);
    void* pMemory;
    if (g_0000000141CF8060)
        pMemory = g_0000000141CF8060(sizeof(Node_1407897D0), 16, 0);
    else
        pMemory = sub_0000000140771E50(sizeof(Node_1407897D0), 16, 0);
    StringRef_1407897D0* pResult = nullptr;
    if (pMemory)
    {
        Node_1407897D0* pNode = new (pMemory) Node_1407897D0(tKey, nHash, tValue);
        NodeRef_14077EC70 tNode((Node_7EF8F0*)pNode);
        unsigned int nBucket = (pMap->nBuckets - 1) & nHash;
        if (nBucket < pMap->nFirst)
            pMap->nFirst = nBucket;
        if (pMap->pBuckets[nBucket].pShared)
            sub_000000014077EC70(tNode.pNode, (Node_7EF8F0*)pMap->pBuckets[nBucket].pShared);
        sub_00000001405AD780(&pMap->pBuckets[nBucket], (Shared_00000001405A5060*)tNode.pNode);
        ++pMap->nCount;
        pResult = &pNode->tValue;
    }
    return pResult;
}
