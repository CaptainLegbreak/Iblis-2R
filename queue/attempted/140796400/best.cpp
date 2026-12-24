// Looks a name up in a locked hash map and returns a new reference to its shared value (null when the name is empty
// or unknown).
struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct Shared_00000001405A5060;
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;
};
void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780
unsigned int sub_00000001407762A0(const void* key, unsigned int len, unsigned int seed);   // 0x00000001407762A0

struct Key_140796400
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08
};
bool sub_0000000140774F60(void* pName, void* pKey);   // 0x0000000140774F60

struct Node_140796400
{
    unsigned char pad00[0x10];
    Node_140796400* pNext;                  // 0x10
    unsigned char pad18[0x8];
    unsigned char tKey[0x8];                // 0x20
    unsigned int nHash;                     // 0x28
    unsigned int nPad2C;
    Shared_00000001405A5060* pValue;        // 0x30
};
struct Map_140796400
{
    unsigned char pad00[0x10];
    unsigned int nBuckets;                  // 0x10
    unsigned int nPad14;
    Node_140796400** ppBuckets;             // 0x18
    unsigned char pad20[0x8];
    CRITICAL_SECTION* pLockStart[1];        // 0x28 (the lock lives here)

    SharedRef_00000001405A5060* Find(SharedRef_00000001405A5060* pResult, const Key_140796400* pKey);
};

static __forceinline Shared_00000001405A5060** Lookup_140796400(Map_140796400* pMap, const Key_140796400* pKey)
{
    unsigned int nHash = sub_00000001407762A0(pKey->pText, pKey->nLength, pKey->nLength);
    Node_140796400* pNode = pMap->ppBuckets[nHash & (pMap->nBuckets - 1)];
    for (; pNode; pNode = pNode->pNext)
        if (pNode->nHash == nHash && sub_0000000140774F60(pNode->tKey, (void*)pKey))
            break;
    return pNode ? &pNode->pValue : nullptr;
}

// 0x0000000140796400
SharedRef_00000001405A5060* Map_140796400::Find(SharedRef_00000001405A5060* pResult, const Key_140796400* pKey)
{
    if (!pKey->nLength)
    {
        pResult->pShared = nullptr;
        return pResult;
    }
    CRITICAL_SECTION* pLock = (CRITICAL_SECTION*)pLockStart;
    SharedRef_00000001405A5060 tFound;
    tFound.pShared = nullptr;
    EnterCriticalSection(pLock);
    Shared_00000001405A5060** ppValue = Lookup_140796400(this, pKey);
    if (ppValue)
    {
        sub_00000001405AD780(&tFound, *ppValue);
        LeaveCriticalSection(pLock);
        pResult->pShared = tFound.pShared;
        return pResult;
    }
    pResult->pShared = nullptr;
    LeaveCriticalSection(pLock);
    return pResult;
}
