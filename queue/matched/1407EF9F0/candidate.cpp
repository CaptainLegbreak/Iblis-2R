// Removes a class from the class registry by name: finds its node in the name's bucket (hash, then text),
// unlinks it, points the bucket at the following node when the bucket started with it, moves the first-used
// bucket index past emptied buckets and counts one class fewer. Returns whether the name was there.

#include <emmintrin.h>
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

    int GetLength() const { return nFlags & 0x3FFFFFFF; }
    const char* GetData() const
    {
        const char* pText = aStorage;
        if (nFlags & 0x80000000)
            pText = pExternal;
        return pText;
    }
};

struct Text_1407E5650
{
    const TextBlock_1407E5650* pBlock;
};

// Compares n bytes, 16 at a time; pA is aligned.
inline bool EqualBytes_1407E5650(const char* pB, const char* pA, int n)
{
    if (pA == pB)
        return true;
    if (*pA != *pB)
        return false;
    const __m128i* pBlockA = (const __m128i*)pA;
    const __unaligned __m128i* pBlockB = (const __unaligned __m128i*)pB;
    while (n >= 16)
    {
        if (_mm_movemask_epi8(_mm_cmpeq_epi8(*pBlockA, *pBlockB)) != 0xFFFF)
            return false;
        n -= 16;
        ++pBlockA;
        ++pBlockB;
    }
    if (n == 0)
        return true;
    return ~(_mm_movemask_epi8(_mm_cmpeq_epi8(*pBlockA, *pBlockB)) | (0xFFFFFFFFu << n)) == 0;
}

// Tells whether two shared strings hold the same text; a missing one equals an empty one.
// 0x00000001407E5650
static __declspec(noinline) bool sub_00000001407E5650(const Text_1407E5650& tA, const Text_1407E5650& tB)
{
    const TextBlock_1407E5650* pA = tA.pBlock;
    const TextBlock_1407E5650* pB = tB.pBlock;
    if ((bool)((pA != nullptr) & (pB != nullptr)))
    {
        const char* pTextA = pA->GetData();
        const char* pTextB = pB->GetData();
        if (pA->GetLength() != pB->GetLength())
            return false;
        return EqualBytes_1407E5650(pTextB, pTextA, pA->GetLength());
    }
    if (pA != nullptr)
        return *pA->GetData() == 0;
    if (pB != nullptr)
        return *pB->GetData() == 0;
    return true;
}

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
extern void* g_0000000141DEA130;   // 0x0000000141DEA130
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

// The length of a shared text, 0 for none.
__forceinline unsigned int Length_1407EF9F0(const Text_1407E5650& t) { return t.pBlock ? t.pBlock->nFlags & 0x3FFFFFFF : 0; }
// The characters of a shared text, which are in place or elsewhere, or null for none.
__forceinline const char* Data_1407EF9F0(const Text_1407E5650& t)
{
    const char* pText = nullptr;
    if (t.pBlock)
    {
        pText = t.pBlock->aStorage;
        if ((int)t.pBlock->nFlags < 0)
            pText = *(const char* const*)pText;
    }
    return pText;
}

__forceinline ClassNode_1407EF9F0* Find_1407EF9F0(ClassNode_1407EF9F0* pNode, unsigned int nHash, const Text_1407E5650& tName)
{
    for (; pNode; pNode = pNode->pNext)
    {
        if (pNode->nHash == nHash && sub_00000001407E5650(pNode->tName, tName))
            break;
    }
    return pNode;
}
// 0x00000001407EF9F0
bool sub_00000001407EF9F0(void* pUnused, const Text_1407E5650& tName)
{
    ClassMap_1407EF9F0* pMap = (ClassMap_1407EF9F0*)g_0000000141DEA130;
    const unsigned int nLength = Length_1407EF9F0(tName);
    const char* pText = Data_1407EF9F0(tName);
    const unsigned int nHash = sub_00000001407E73C0(pText, nLength, nLength);
    const unsigned int nIndex = nHash & (pMap->nBuckets - 1);

    ClassNode_1407EF9F0* pNode = Find_1407EF9F0(pMap->ppBuckets[nIndex], nHash, tName);
    if (!pNode)
        return false;

    {
        LocalRef_1407EF9F0 tNext(pNode->pNext);
        sub_00000001407EF8F0((Node_7EF8F0*)pNode);
        if (pNode == pMap->ppBuckets[nIndex])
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
