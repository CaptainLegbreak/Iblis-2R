#include <atomic>
void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
const char* FMOD_ErrorString(int nResult);   // 0x0000000140D57D50
#define LOG_FMOD_ERROR(szText, nResult) sub_0000000140BD1C10("SoundEngine", 4, "<>", 0, "%s %s", szText, FMOD_ErrorString(nResult))
#define LOG_INTERNAL_ERROR(szText) sub_0000000140BD1C10("SoundEngine", 4, "<>", 0, "%s %s", "INTERNAL", szText)
// The shared pointer's control block.
struct RefCount
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;
    std::atomic<long> nUses;            // 0x08
    std::atomic<long> nWeaks;           // 0x0C

    void Release()
    {
        if (nUses.fetch_sub(1) == 1)
        {
            Destroy();
            if (nWeaks.fetch_sub(1) - 1 == 0)
                DeleteThis();
        }
    }
};
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Source
{
    unsigned long long nHandle;             // 0x00
};
struct Entry
{
    char unk0x00[8];
    RefCount* pRep;                         // 0x08
    Source* pSource;                        // 0x10
};
// A reference to an entry.
struct EntryRef
{
    Entry* pEntry;                          // 0x00
    RefCount* pRep;                         // 0x08

    bool IsEmpty() const { return pEntry->pRep ? pEntry->pRep->nUses.load() == 0 : true; }
};
struct Pair_140D5EF60
{
    void* pFirst;                           // 0x00
    RefCount* pSecond;                      // 0x08

    ~Pair_140D5EF60()
    {
        if (pSecond)
            pSecond->Release();
    }
};
struct Node_140D5EF60
{
    Node_140D5EF60* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Pair_140D5EF60 tValue;                  // 0x10
};
inline unsigned long long Hash(unsigned long long nHash)
{
    nHash ^= nHash >> 33;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}
struct Map_140D5EF60
{
    unsigned long long nBucketCount;        // 0x00
    Node_140D5EF60** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Pair_140D5EF60* sub_0000000140D5EF60(const unsigned long long& nKeyRef);   // 0x0000000140D5EF60
    void Erase(const unsigned long long& nKeyRef)
    {
        if (!ppBuckets)
            return;
        Node_140D5EF60** ppSlot = &ppBuckets[Hash(nKeyRef) & (nBucketCount - 1)];
        for (Node_140D5EF60* pCur = *ppSlot; pCur; pCur = *ppSlot)
        {
            if (nKeyRef == pCur->nKey)
                break;
            ppSlot = &pCur->pNext;
        }
        Node_140D5EF60* pNode = *ppSlot;
        if (pNode)
        {
            Node_140D5EF60* const pNext = pNode->pNext;
            pNode->~Node_140D5EF60();
            sub_0000000140BB4BD0()->Free(pNode);
            *ppSlot = pNext;
            --nSize;
        }
    }
};
struct Handle_1401ADFB0
{
    void* pObject;                          // 0x00
    void* pControl;                         // 0x08
    Handle_1401ADFB0& operator=(const Handle_1401ADFB0& tOther);   // 0x00000001401ADFB0
};
int sub_0000000140D81910(unsigned long long nHandle, void** ppUserData);   // 0x0000000140D81910
int sub_0000000140D7F5E0(unsigned long long nHandle, bool bEnabled);   // 0x0000000140D7F5E0
int sub_0000000140D81810(unsigned long long nHandle, void* pUserData);   // 0x0000000140D81810

struct Owner_140D593E0
{
    char unk0x00[0x70];
    Map_140D5EF60 tPlaying;                 // 0x70
    unsigned long long nLastKey;            // 0x90

    void NextKey(unsigned long long* pnKey)
    {
        *pnKey = ++nLastKey;
        if (nLastKey == 0)
        {
            nLastKey = 1;
            *pnKey = 1;
        }
    }
};

// Pauses a sound or lets it go on. A sound that plays is kept in the engine's map, under the key its channel holds.
// 0x0000000140D5C5F0
bool sub_0000000140D5C5F0(Owner_140D593E0* pOwner, EntryRef* pRef, bool bPaused)
{
    if (!pRef->pEntry || pRef->IsEmpty())
        return false;
    Source* const pSource = pRef->pEntry->pSource;
    if (!pSource)
        return false;
    if (!pSource->nHandle)
        return false;
    const unsigned long long nHandle = pSource->nHandle;
    unsigned long long nKey;
    int nResult;
    if (bPaused)
    {
        nKey = 0;
        sub_0000000140D81910(nHandle, reinterpret_cast<void**>(&nKey));
        pOwner->tPlaying.Erase(nKey);
        nResult = sub_0000000140D7F5E0(pSource->nHandle, bPaused);
    }
    else
    {
    pOwner->NextKey(&nKey);
    *reinterpret_cast<Handle_1401ADFB0*>(pOwner->tPlaying.sub_0000000140D5EF60(nKey)) = *reinterpret_cast<const Handle_1401ADFB0*>(pRef);
    nResult = sub_0000000140D81810(pSource->nHandle, reinterpret_cast<void*>(nKey));
    if (nResult != 0)
    {
        LOG_FMOD_ERROR("Failed to set the user data: ", nResult);
        return false;
    }
    nResult = sub_0000000140D7F5E0(pSource->nHandle, false);
    if (nResult != 0)
        LOG_FMOD_ERROR("Failed to set the user data: ", nResult);
    }
    return nResult == 0;
}
