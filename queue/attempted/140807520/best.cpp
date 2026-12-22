// Looks a name up in a locked hash map and returns a new reference to its shared value (null when the name is empty
// or unknown).
struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct Shared_0000000140614050;
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;
};
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0
unsigned int sub_00000001407E73C0(const void* key, unsigned int len, unsigned int seed);   // 0x00000001407E73C0

struct Key_140807520
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08
};
bool sub_00000001407E6080(void* pName, void* pKey);   // 0x00000001407E6080

struct Node_140807520
{
    unsigned char pad00[0x10];
    Node_140807520* pNext;                  // 0x10
    unsigned char pad18[0x8];
    unsigned char tKey[0x8];                // 0x20
    unsigned int nHash;                     // 0x28
    unsigned int nPad2C;
    Shared_0000000140614050* pValue;        // 0x30
};
struct Map_140807520
{
    unsigned char pad00[0x10];
    unsigned int nBuckets;                  // 0x10
    unsigned int nPad14;
    Node_140807520** ppBuckets;             // 0x18
    unsigned char pad20[0x8];
    CRITICAL_SECTION* pLockStart[1];        // 0x28 (the lock lives here)

    SharedRef_0000000140614050* Find(SharedRef_0000000140614050* pResult, const Key_140807520* pKey);
};

static __forceinline Shared_0000000140614050** Lookup_140807520(Map_140807520* pMap, const Key_140807520* pKey)
{
    unsigned int nHash = sub_00000001407E73C0(pKey->pText, pKey->nLength, pKey->nLength);
    Node_140807520* pNode = pMap->ppBuckets[nHash & (pMap->nBuckets - 1)];
    for (; pNode; pNode = pNode->pNext)
        if (pNode->nHash == nHash && sub_00000001407E6080(pNode->tKey, (void*)pKey))
            break;
    return pNode ? &pNode->pValue : nullptr;
}

// 0x0000000140807520
SharedRef_0000000140614050* Map_140807520::Find(SharedRef_0000000140614050* pResult, const Key_140807520* pKey)
{
    if (!pKey->nLength)
    {
        pResult->pShared = nullptr;
        return pResult;
    }
    CRITICAL_SECTION* pLock = (CRITICAL_SECTION*)pLockStart;
    SharedRef_0000000140614050 tFound;
    tFound.pShared = nullptr;
    EnterCriticalSection(pLock);
    Shared_0000000140614050** ppValue = Lookup_140807520(this, pKey);
    if (ppValue)
    {
        sub_000000014061D0E0(&tFound, *ppValue);
        LeaveCriticalSection(pLock);
        pResult->pShared = tFound.pShared;
        return pResult;
    }
    pResult->pShared = nullptr;
    LeaveCriticalSection(pLock);
    return pResult;
}
