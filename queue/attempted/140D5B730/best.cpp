#include <atomic>
struct Settings_0000000140D5E9C0;
struct Holder_0000000140D5E9C0 { void* pFirst; Settings_0000000140D5E9C0* pSettings; };
extern Holder_0000000140D5E9C0* g_0000000141998658;   // 0x0000000141998658
struct Link
{
    Link* pNext;                            // 0x00
    Link* pPrevious;                        // 0x08
};
struct SystemList
{
    void* p00;                              // 0x00
    Link tHead;                             // 0x08
};
struct System
{
    char unk0x000[8];
    Link tLink;                             // 0x008
};
inline bool Contains(Link* pHead, Link* pTarget)
{
    Link* pLink = pHead->pNext;
    do
    {
        if (pLink == pTarget)
            return true;
        pLink = pLink->pNext;
    } while (pLink != pHead);
    return false;
}

// Checks that a system is one of those that exist.
inline int Validate(System* pSystem, System** ppSystem)
{
    if (!pSystem || !Contains(&static_cast<SystemList*>(g_0000000141998658->pFirst)->tHead, &pSystem->tLink))
        return 0x24;
    *ppSystem = pSystem;
    return 0;
}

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
    char unk0x08[8];
    unsigned int nPositionUnit;             // 0x10
    unsigned int nPosition;                 // 0x14
    char unk0x18[0x8C];
    unsigned int nChanged;                  // 0xA4
    char unk0xA8[8];
    void (*pfnStarted)(void* pContext);     // 0xB0
    void* pContext;                         // 0xB8
};
struct SoundFile;
struct SoundData
{
    char unk0x00[0x10];
    SoundFile* pFile;                       // 0x10
};
struct Entry
{
    char unk0x00[8];
    RefCount* pRep;                         // 0x08
    Source* pSource;                        // 0x10
    char unk0x18[8];
    SoundData* pData;                       // 0x20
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
int sub_0000000140D7F5E0(unsigned long long nHandle, bool bEnabled);   // 0x0000000140D7F5E0
int sub_0000000140D81810(unsigned long long nHandle, void* pUserData);   // 0x0000000140D81810

int sub_0000000140D80590(unsigned long long nHandle);   // 0x0000000140D80590
int sub_0000000140D8ECF0(System* pSystem, int nChannel, SoundFile* pSound, bool bPaused, unsigned long long* pnHandle);   // 0x0000000140D8ECF0
enum { FMOD_CHANNEL_FREE = -1 };

// FMOD::System::playSound.
inline int PlaySound(System* pThis, int nChannel, SoundFile* pSound, bool bPaused, unsigned long long* pnHandle)
{
    System* pSystem;
    const int nResult = Validate(pThis, &pSystem);
    if (nResult != 0)
        return nResult;
    return sub_0000000140D8ECF0(pSystem, nChannel, pSound, bPaused, pnHandle);
}
struct Owner_140D593E0;
bool sub_0000000140D593E0(Owner_140D593E0* pOwner, EntryRef* pRef, bool bAll);   // 0x0000000140D593E0

struct Owner_140D593E0
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53();
    virtual bool IsPlaying(EntryRef* pRef);   // 0x1B0
    char unk0x08[0x10];
    System* pSystem;                        // 0x18
    char unk0x20[0x50];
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

// Starts a sound that doesn't play yet, or gives one that does its settings again; then tells whoever waits for it.
// 0x0000000140D5B730
bool sub_0000000140D5B730(Owner_140D593E0* pOwner, EntryRef* pRef)
{
    if (!pRef->pEntry || pRef->IsEmpty())
    {
        LOG_INTERNAL_ERROR("Attempted to play a invalid/blank AudioInstance");
        return false;
    }
    Entry* const pEntry = pRef->pEntry;
    Source* const pSource = pEntry->pSource;
    SoundFile* const pFile = pEntry->pData->pFile;
    if (!(pSource->nChanged & 0x200))
    {
        pSource->nPositionUnit = 1;
        pSource->nPosition = 0;
    }
    if (!pOwner->IsPlaying(pRef))
    {
        int nResult = PlaySound(pOwner->pSystem, FMOD_CHANNEL_FREE, pFile, true, &pSource->nHandle);
        if (nResult != 0 || !pSource->nHandle)
        {
            LOG_FMOD_ERROR("Failed to create AudioInstance:", nResult);
            return false;
        }
        sub_0000000140D80590(pSource->nHandle);
        sub_0000000140D593E0(pOwner, pRef, true);
        unsigned long long nKey;
        pOwner->NextKey(&nKey);
        *reinterpret_cast<Handle_1401ADFB0*>(pOwner->tPlaying.sub_0000000140D5EF60(nKey)) = *reinterpret_cast<const Handle_1401ADFB0*>(pRef);
        if (sub_0000000140D81810(pSource->nHandle, reinterpret_cast<void*>(nKey)) != 0)
        {
            LOG_INTERNAL_ERROR("Failed to set Userdata on callback");
            return false;
        }
        nResult = sub_0000000140D7F5E0(pSource->nHandle, false);
        if (nResult != 0)
        {
            LOG_FMOD_ERROR("Failed to play AudioInstance:", nResult);
            return false;
        }
    }
    sub_0000000140D80590(pSource->nHandle);
    sub_0000000140D593E0(pOwner, pRef, false);
    if (pSource->pfnStarted)
        pSource->pfnStarted(pSource->pContext);
    return true;
}
