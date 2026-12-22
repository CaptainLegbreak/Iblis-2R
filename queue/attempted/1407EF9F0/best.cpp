// Removes a class from the class registry by name: finds its node in the name's bucket (hash, then text),
// unlinks it, points the bucket at the following node when the bucket started with it, moves the first-used
// bucket index past emptied buckets and counts one class fewer. Returns whether the name was there.

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};

inline void Release_1407EF9F0(Shared_0000000140614050* pShared)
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

// A shared string's block: flags with the length, then the text in place, or a pointer to it when the top flag is set.
struct TextBlock_1407E5650
{
    unsigned char aHeader[16];                // 0x00
    unsigned int nFlags;                      // 0x10, length in the low 30 bits
    unsigned char pad14[12];
    union                                     // 0x20
    {
        const char* pExternal;
        char aStorage[16];
    };
};

struct Text_1407E5650
{
    const TextBlock_1407E5650* pBlock;
};

bool sub_00000001407E5650(const Text_1407E5650& tA, const Text_1407E5650& tB);   // 0x00000001407E5650
unsigned int sub_00000001407E73C0(const void* key, unsigned int len, unsigned int seed);   // 0x00000001407E73C0

struct Node_7EF8F0;
void sub_00000001407EF8F0(Node_7EF8F0* p);   // 0x00000001407EF8F0

struct ClassNode_1407EF9F0 : Shared_0000000140614050
{
    ClassNode_1407EF9F0* pNext;             // 0x10
    void* p18;                              // 0x18
    Text_1407E5650 tName;                   // 0x20
    unsigned int nHash;                     // 0x28
};

struct ClassMap_1407EF9F0
{
    unsigned int nBuckets;                  // 0x00
    ClassNode_1407EF9F0** ppBuckets;        // 0x08
    unsigned int nFirstUsed;                // 0x10
    unsigned int nCount;                    // 0x14
};
extern ClassMap_1407EF9F0* g_0000000141DEA130;   // 0x0000000141DEA130
// iblis: differs the class map seen with its first-used index and count

inline void Assign_1407EF9F0(ClassNode_1407EF9F0*& pRef, ClassNode_1407EF9F0* pShared)
{
    ClassNode_1407EF9F0* pOld = pRef;
    if (pShared == pOld)
        return;
    if (pShared)
    {
        _InterlockedIncrement(&pShared->nRefs);
        pOld = pRef;
    }
    pRef = pShared;
    Release_1407EF9F0(pOld);
}

struct LocalRef_1407EF9F0
{
    ClassNode_1407EF9F0* p;
    LocalRef_1407EF9F0(ClassNode_1407EF9F0* pShared)
        : p(pShared)
    {
        if (p)
            _InterlockedIncrement(&p->nRefs);
    }
    ~LocalRef_1407EF9F0()
    {
        Release_1407EF9F0(p);
    }
};

// 0x00000001407EF9F0
bool sub_00000001407EF9F0(void* pUnused, const Text_1407E5650& tName)
{
    ClassMap_1407EF9F0* pMap = g_0000000141DEA130;
    unsigned int nLength;
    const char* pText;
    if (const TextBlock_1407E5650* pBlock = tName.pBlock)
    {
        nLength = *(const volatile unsigned int*)((const char*)pBlock + 0x10) & 0x3FFFFFFF;   // non-original: volatile keeps this read apart from the flag's
        pText = pBlock->aStorage;
        if (((const int*)pBlock)[4] < 0)
            pText = *(const char* const*)pText;
    }
    else
    {
        nLength = 0;
        pText = nullptr;
    }
    const unsigned int nHash = sub_00000001407E73C0(pText, nLength, nLength);
    const unsigned int nIndex = nHash & (pMap->nBuckets - 1);

    ClassNode_1407EF9F0* pNode = pMap->ppBuckets[nIndex];
    for (; pNode; pNode = pNode->pNext)
    {
        if (pNode->nHash == nHash && sub_00000001407E5650(pNode->tName, tName))
            break;
    }
    if (!pNode)
        return false;

    {
        LocalRef_1407EF9F0 tNext(pNode->pNext);
        sub_00000001407EF8F0((Node_7EF8F0*)pNode);
        if (pMap->ppBuckets[nIndex] == pNode)
            Assign_1407EF9F0(pMap->ppBuckets[nIndex], tNext.p);
    }

    if (nIndex == pMap->nFirstUsed && !pMap->ppBuckets[nIndex])
    {
        unsigned int i = nIndex + 1;
        while (i != pMap->nBuckets && !pMap->ppBuckets[i])
            ++i;
        pMap->nFirstUsed = i;
    }
    --pMap->nCount;
    return true;
}
