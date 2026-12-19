extern "C" long _InterlockedIncrement(long volatile* pValue);
extern "C" long _InterlockedExchangeAdd(long volatile* pValue, long nValue);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)

struct RefObject_140EEA9F0
{
    virtual void Slot0();
    virtual void Destroy();
    long nRefCount;                         // 0x08
};

struct RefPtr_140EEA9F0
{
    RefObject_140EEA9F0* pObject;           // 0x00
};

struct Owner_140EEA9F0
{
    char _unk0x00[0x30];
    char aTable[1];                         // 0x30
};

extern char* g_0000000141E0E8F0;   // 0x0000000141E0E8F0

bool sub_0000000140EEABA0(Owner_140EEA9F0* pOwner, void* pFirst, void* pSecond);   // 0x0000000140EEABA0
RefPtr_140EEA9F0* sub_0000000140EEC9D0(void* pTable, RefPtr_140EEA9F0* pResult, void* pUnused, char* pKey, void* pExtra);   // 0x0000000140EEC9D0

// Checks the two arguments with 0x140EEABA0; on failure the result is empty. Otherwise looks the entry up in the
// owner's table at +0x30 and returns a new reference to what it found.
// 0x0000000140EEA9F0
RefPtr_140EEA9F0* sub_0000000140EEA9F0(Owner_140EEA9F0* pOwner, RefPtr_140EEA9F0* pResult, void* pFirst, void* pSecond, void* pExtra)
{
    if (!sub_0000000140EEABA0(pOwner, pFirst, pSecond))
    {
        pResult->pObject = nullptr;
        return pResult;
    }
    RefPtr_140EEA9F0 tFound;
    RefObject_140EEA9F0* pObject = sub_0000000140EEC9D0(pOwner->aTable, &tFound, nullptr, g_0000000141E0E8F0 + 0xB2A0, pExtra)->pObject;
    if (pObject)
        _InterlockedIncrement(&pObject->nRefCount);
    RefObject_140EEA9F0* pOld = tFound.pObject;
    if (pOld && _InterlockedExchangeAdd(&pOld->nRefCount, -1) == 1)
        pOld->Destroy();
    pResult->pObject = pObject;
    return pResult;
}
