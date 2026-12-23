// iblis: std:c++17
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
struct Entry;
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
struct Map
{
    unsigned long long nBucketCount;        // 0x00
    Node** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Node* Find(const unsigned long long& nKeyRef) const
    {
        if (!ppBuckets)
            return nullptr;
        Node** ppSlot = &ppBuckets[Hash(nKeyRef) & (nBucketCount - 1)];
        for (Node* pCur = *ppSlot; pCur; pCur = *ppSlot)
        {
            if (nKeyRef == pCur->nKey)
                break;
            ppSlot = &pCur->pNext;
        }
        return *ppSlot;
    }
};
int sub_0000000140D81910(unsigned long long nHandle, void** ppUserData);   // 0x0000000140D81910
typedef float (*RolloffFunction)(SharedPtr<Entry> tSound, float fDistance);
struct sub_0000000140D58220_Hooks
{
    char unk0x00[0x70];
    Map tPlaying;                           // 0x70
    char unk0x90[0x60];
    RolloffFunction pfnRolloff;             // 0xF0
};
extern sub_0000000140D58220_Hooks* g_0000000141F64C28;   // 0x0000000141F64C28

// FMOD asks how loud a channel is at a distance: the game's own function answers, for a sound that is still known.
// 0x0000000140D58250
float sub_0000000140D58250(unsigned long long nHandle, float fDistance)
{
    if (!nHandle)
        return 1.0f;
    SharedPtr<Entry> tSound;
    unsigned long long nKey = 0;
    const int nResult = sub_0000000140D81910(nHandle, reinterpret_cast<void**>(&nKey));
    if (const Node* const pNode = g_0000000141F64C28->tPlaying.Find(nKey))
        tSound = pNode->tValue;
    else
        LOG_INTERNAL_ERROR("Could not find audio instance for rolloff callback!");
    if (nResult == 0 && tSound.pObject && g_0000000141F64C28->pfnRolloff)
        return g_0000000141F64C28->pfnRolloff(tSound, fDistance);
    return 1.0f;
}
