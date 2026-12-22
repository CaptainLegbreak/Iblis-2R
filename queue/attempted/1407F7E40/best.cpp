#include <new>
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
extern const char g_00000001417566F8[];   // 0x00000001417566F8
unsigned int sub_00000001407E73C0(const void* key, unsigned int len, unsigned int seed);   // 0x00000001407E73C0

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;
};
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0

static __forceinline void Release_1407EFD90(Shared_0000000140614050* pShared)
{
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pShared, 0);
        else
            sub_00000001407E3030(pShared, 0);
    }
}

struct Node_1407EFD90;
struct NodeRef_1407EFD90
{
    Node_1407EFD90* pNode;
    NodeRef_1407EFD90(Node_1407EFD90* pNodeIn) : pNode(pNodeIn) { if (pNode) _InterlockedIncrement(&((Shared_0000000140614050*)pNode)->nRefs); }
    NodeRef_1407EFD90(const NodeRef_1407EFD90& other) : pNode(other.pNode) { if (pNode) _InterlockedIncrement(&((Shared_0000000140614050*)pNode)->nRefs); }
    ~NodeRef_1407EFD90() { Release_1407EFD90((Shared_0000000140614050*)pNode); }
};

// A shared string; the length's top bit clear says the text is not inside.
struct String_1407FA8F0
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
struct StringRef_1407FA8F0
{
    String_1407FA8F0* pString;

    StringRef_1407FA8F0(const StringRef_1407FA8F0& other) : pString(other.pString) { if (pString) _InterlockedIncrement(&pString->nRefs); }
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

struct NodeBase_1407FA8F0
{
    const void* pVtbl;                      // 0x00
    long volatile nRefs;                    // 0x08
    int nUnk0C;                             // 0x0C
    Shared_0000000140614050* pPrevious;     // 0x10
    Shared_0000000140614050* pNext;         // 0x18

    NodeBase_1407FA8F0()
    {
        nRefs = 0;
        nUnk0C = 0;
        pPrevious = nullptr;
        pNext = nullptr;
        pVtbl = g_00000001417566F8;
    }
};
struct Node_1407FA8F0 : NodeBase_1407FA8F0
{
    StringRef_1407FA8F0 tKey;               // 0x20
    unsigned int nHash;                     // 0x28
    StringRef_1407FA8F0 tValue;             // 0x30

    Node_1407FA8F0(const StringRef_1407FA8F0& tKeyIn, unsigned int nHashIn, const StringRef_1407FA8F0& tValueIn)
        : NodeBase_1407FA8F0(), tKey(tKeyIn), nHash(nHashIn), tValue(tValueIn)
    {
    }
};
bool sub_00000001407E5650(void* pFirst, void* pSecond);   // 0x00000001407E5650
struct Node_7EF8F0;
void sub_00000001407EF8F0(Node_7EF8F0* p);   // 0x00000001407EF8F0

struct Map_1407FA8F0
{
    unsigned int nBuckets;                  // 0x00
    SharedRef_0000000140614050* pBuckets;   // 0x08
    unsigned int nFirst;                    // 0x10
    int nCount;                             // 0x14
};

// Removes the key's node from the map: unlinks it from its bucket's ring, moves the bucket to the previous node when it
// was the bucket's head, keeps the first used bucket up to date. False when the key is not there.
// 0x00000001407F7E40
bool sub_00000001407F7E40(Map_1407FA8F0* pMap, const StringRef_1407FA8F0& tKey)
{
    unsigned int nLength;
    const char* pText;
    if (String_1407FA8F0* pString = tKey.pString)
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
    unsigned int nHash = sub_00000001407E73C0(pText, nLength, nLength);
    unsigned int nBucket = (pMap->nBuckets - 1) & nHash;
    Node_1407FA8F0* pNode = (Node_1407FA8F0*)pMap->pBuckets[nBucket].pShared;
    for (; pNode; pNode = (Node_1407FA8F0*)pNode->pPrevious)
    {
        if (pNode->nHash == nHash && sub_00000001407E5650(&pNode->tKey, (void*)&tKey))
            break;
    }
    if (!pNode)
        return false;
    NodeRef_1407EFD90 tPrevious((Node_1407EFD90*)pNode->pPrevious);
    sub_00000001407EF8F0((Node_7EF8F0*)pNode);
    SharedRef_0000000140614050* pHead = &pMap->pBuckets[nBucket];
    if ((Node_1407FA8F0*)pHead->pShared == pNode)
        sub_000000014061D0E0(pHead, (Shared_0000000140614050*)tPrevious.pNode);
    tPrevious.~NodeRef_1407EFD90();
    if (nBucket == pMap->nFirst && !pMap->pBuckets[nBucket].pShared)
    {
        unsigned int i = nBucket + 1;
        while (i != pMap->nBuckets && !pMap->pBuckets[i].pShared)
            ++i;
        pMap->nFirst = i;
    }
    --pMap->nCount;
    return true;
}
