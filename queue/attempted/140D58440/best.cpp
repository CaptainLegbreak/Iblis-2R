// iblis: std:c++17
#include <atomic>
#include <new>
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

    // Adds a user unless the last one is gone.
    bool AddUse()
    {
        long n = nUses.load();
        while (n != 0)
        {
            if (nUses.compare_exchange_weak(n, n + 1))
                return true;
        }
        return false;
    }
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
template<class T> struct SharedPtr
{
    T* pObject;                             // 0x00
    RefCount* pRep;                         // 0x08

    SharedPtr() : pObject(nullptr), pRep(nullptr) {}
    SharedPtr(const SharedPtr& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        if (pRep && !pRep->AddUse())
            pObject = nullptr;
    }
    SharedPtr& operator=(const SharedPtr& tOther)
    {
        RefCount* const pCount = tOther.pRep;
        T* p = tOther.pObject;
        if (pCount && !pCount->AddUse())
            p = nullptr;
        pObject = p;
        RefCount* const pOld = pRep;
        pRep = pCount;
        if (pOld)
            pOld->Release();
        return *this;
    }
    ~SharedPtr()
    {
        if (pRep)
            pRep->Release();
    }
};
struct Source
{
    unsigned long long nHandle;             // 0x00
    char unk0x08[0xB8];
    void (*pfnFinished)(void* pContext);    // 0xC0
    void* pFinishedContext;                 // 0xC8
};
struct Entry
{
    char unk0x00[0x10];
    Source* pSource;                        // 0x10
};
struct Node
{
    Node* pNext;                            // 0x00
    unsigned long long nKey;                // 0x08
    SharedPtr<Entry> tValue;                // 0x10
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
struct Iterator_140D5F0E0
{
    Node* pNode;                            // 0x00
    Node** ppBucket;                        // 0x08
    Node** ppEnd;                           // 0x10
};
struct Map
{
    unsigned long long nBucketCount;        // 0x00
    Node** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    // Takes a sound out of the map; the iterator it returns isn't used here.
    Iterator_140D5F0E0 Erase(const Iterator_140D5F0E0& tWhere);   // 0x0000000140D5F0E0

    Iterator_140D5F0E0 End() const { return { nullptr, ppBuckets + nBucketCount, ppBuckets + nBucketCount }; }
    bool Find(const unsigned long long& nKeyRef, Iterator_140D5F0E0* pFound) const
    {
        if (!ppBuckets)
            return false;
        Node** const ppBucket = &ppBuckets[Hash(nKeyRef) & (nBucketCount - 1)];
        Node** ppSlot = ppBucket;
        for (Node* pCur = *ppSlot; pCur; pCur = *ppSlot)
        {
            if (nKeyRef == pCur->nKey)
                break;
            ppSlot = &pCur->pNext;
        }
        if (!*ppSlot)
            return false;
        pFound->pNode = *ppSlot;
        pFound->ppBucket = ppBucket;
        pFound->ppEnd = ppBuckets + nBucketCount;
        return true;
    }
};
int sub_0000000140D81910(unsigned long long nHandle, void** ppUserData);   // 0x0000000140D81910
struct Element_140CA8170
{
    void* pObject;                          // 0x00
    void* pControl;                         // 0x08
};
struct Deque_140CA8170;
Element_140CA8170* sub_0000000140CA8170(Deque_140CA8170* pThis);   // 0x0000000140CA8170
struct sub_0000000140D58220_Hooks
{
    char unk0x00[0x20];
    bool bEnabled;                          // 0x20
    char unk0x21[0x2F];
    char aFinished[0x20];                   // 0x50, a Deque_140CA8170
    Map tPlaying;                           // 0x70
};
extern sub_0000000140D58220_Hooks* g_0000000141F64C28;   // 0x0000000141F64C28

// FMOD says that a channel stopped: its sound leaves the engine's map, whoever waits for it is told, and it is kept for the
// next update to finish.
// 0x0000000140D58440
int sub_0000000140D58440(unsigned long long nHandle, int nEvent)
{
    if (nEvent == 0 && nHandle)
    {
        SharedPtr<Entry> tSound;
        unsigned long long nKey = 0;
        const int nResult = sub_0000000140D81910(nHandle, reinterpret_cast<void**>(&nKey));
        Iterator_140D5F0E0 tFound;
        if (g_0000000141F64C28->tPlaying.Find(nKey, &tFound))
        {
            tSound = tFound.pNode->tValue;
            Iterator_140D5F0E0 tWhere = tFound;
            g_0000000141F64C28->tPlaying.Erase(tWhere);
        }
        else
        {
            LOG_INTERNAL_ERROR("Could not find audio instance that was stopped");
        }
        if (nResult == 0 && tSound.pObject)
        {
            if (Source* const pSource = tSound.pObject->pSource)
            {
                if (pSource->pfnFinished && g_0000000141F64C28->bEnabled)
                    pSource->pfnFinished(pSource->pFinishedContext);
                pSource->nHandle = 0;
            }
            new (sub_0000000140CA8170(reinterpret_cast<Deque_140CA8170*>(g_0000000141F64C28->aFinished))) SharedPtr<Entry>(tSound);
        }
    }
    return 0;
}
