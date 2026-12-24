extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedCompareExchange)
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_14089E520 { virtual void Slot0(); virtual void Slot1(); virtual void Destroy(); virtual void DeleteThis(); long volatile nUses, nWeaks; };
struct Handle_14089E520
{
    void* pObject;
    void* pControl;
    Handle_14089E520& operator=(const Handle_14089E520&);   // 0x0000000140170660
    Handle_14089E520(const Handle_14089E520& tHandle)
    {
        pObject = tHandle.pObject;
        pControl = tHandle.pControl;
        if (RefCount_14089E520* pRep = (RefCount_14089E520*)tHandle.pControl)
        {
            long nCount = pRep->nUses;
            for (;;)
            {
                if (nCount == 0)
                {
                    pObject = nullptr;
                    break;
                }
                long nOld = _InterlockedCompareExchange(&pRep->nUses, nCount + 1, nCount);
                if (nOld == nCount)
                    break;
                nCount = nOld;
            }
        }
    }
    ~Handle_14089E520()
    {
        auto p = (RefCount_14089E520*)pControl;
        if (p && _InterlockedExchangeAdd(&p->nUses, -1) == 1)
        {
            p->Destroy();
            long n = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (n - 1 == 0)
                p->DeleteThis();
        }
    }
};

struct Body_1408F6BD0;
struct Owner_1408F6BD0;
Body_1408F6BD0* sub_00000001408F6BD0(Owner_1408F6BD0* pOwner, void* pPosition, Handle_14089E520 tValue);   // 0x00000001408F6BD0

struct Owner_1408F6B30;
Owner_1408F6B30* sub_00000001408F6B30(Owner_1408F6B30* pOwner, void* pValue);   // 0x00000001408F6B30

struct Array_1407D2660;
struct Shared_1407D2660;
void sub_00000001407D2660(Array_1407D2660* pArray, Shared_1407D2660* const& pValue);   // 0x00000001407D2660
Array_1407D2660* sub_00000001409066F0(void* pMap, const int* pKey);   // 0x00000001409066F0

struct SharedList_1408F8B40
{
    Shared_1407D2660** pData;           // 0x00
    unsigned long long nCount;          // 0x08
};

struct Settings_1408F8B40
{
    unsigned char aBytes[20];
};

struct Entry_1408F8B40
{
    char aPad0[0x60];
    char tMap[0xFC - 0x60];             // 0x60
    Settings_1408F8B40 tSettings;       // 0xFC
};

inline void AddAll_1408F8B40(Array_1407D2660* pArray, Shared_1407D2660** pFirst, Shared_1407D2660** pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_00000001407D2660(pArray, *pFirst);
}

struct Builder_1408F8B40
{
    Owner_1408F6BD0* pOwner;            // 0x00
    void** ppValue;                     // 0x08
    SharedList_1408F8B40* pShared;      // 0x10
    Settings_1408F8B40* pSettings;      // 0x18

    Entry_1408F8B40* sub_00000001408F8B40(void* pPosition, Handle_14089E520 tHandle);
};

// Inserts a strong copy of the handle into the owner's list, appends the value, adds every shared entry under
// key 10 of the new entry's map and copies the 20-byte settings block into it.
// 0x00000001408F8B40
Entry_1408F8B40* Builder_1408F8B40::sub_00000001408F8B40(void* pPosition, Handle_14089E520 tHandle)
{
    Owner_1408F6BD0* pList = pOwner;
    Body_1408F6BD0* pBody = sub_00000001408F6BD0(pList, pPosition, tHandle);
    void* pValue = *ppValue;
    Entry_1408F8B40* pEntry = (Entry_1408F8B40*)sub_00000001408F6B30((Owner_1408F6B30*)pBody, pValue);
    int nKey = 10;
    AddAll_1408F8B40(sub_00000001409066F0(pEntry->tMap, &nKey), pShared->pData, pShared->pData + pShared->nCount);
    pEntry->tSettings = *pSettings;
    return pEntry;
}
