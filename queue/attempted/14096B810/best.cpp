extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedCompareExchange)
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_14090FB40 { virtual void Slot0(); virtual void Slot1(); virtual void Destroy(); virtual void DeleteThis(); long volatile nUses, nWeaks; };
struct Handle_14090FB40
{
    void* pObject;
    void* pControl;
    Handle_14090FB40& operator=(const Handle_14090FB40&);   // 0x00000001401ADFB0
    Handle_14090FB40(const Handle_14090FB40& tHandle)
    {
        pObject = tHandle.pObject;
        pControl = tHandle.pControl;
        if (RefCount_14090FB40* pRep = (RefCount_14090FB40*)tHandle.pControl)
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
    ~Handle_14090FB40()
    {
        auto p = (RefCount_14090FB40*)pControl;
        if (p && _InterlockedExchangeAdd(&p->nUses, -1) == 1)
        {
            p->Destroy();
            long n = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (n - 1 == 0)
                p->DeleteThis();
        }
    }
};

struct Body_1409698A0;
struct Owner_1409698A0;
Body_1409698A0* sub_00000001409698A0(Owner_1409698A0* pOwner, void* pPosition, Handle_14090FB40 tValue);   // 0x00000001409698A0

struct Owner_140969800;
Owner_140969800* sub_0000000140969800(Owner_140969800* pOwner, void* pValue);   // 0x0000000140969800

struct Array_1408437D0;
struct Shared_1408437D0;
void sub_00000001408437D0(Array_1408437D0* pArray, Shared_1408437D0* const& pValue);   // 0x00000001408437D0
Array_1408437D0* sub_00000001409790C0(void* pMap, const int* pKey);   // 0x00000001409790C0

struct SharedList_14096B810
{
    Shared_1408437D0** pData;           // 0x00
    unsigned long long nCount;          // 0x08
};

struct Settings_14096B810
{
    unsigned char aBytes[20];
};

struct Entry_14096B810
{
    char aPad0[0x60];
    char tMap[0xFC - 0x60];             // 0x60
    Settings_14096B810 tSettings;       // 0xFC
};

inline void AddAll_14096B810(Array_1408437D0* pArray, Shared_1408437D0** pFirst, Shared_1408437D0** pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_00000001408437D0(pArray, *pFirst);
}

struct Builder_14096B810
{
    Owner_1409698A0* pOwner;            // 0x00
    void** ppValue;                     // 0x08
    SharedList_14096B810* pShared;      // 0x10
    Settings_14096B810* pSettings;      // 0x18

    Entry_14096B810* sub_000000014096B810(void* pPosition, Handle_14090FB40 tHandle);
};

// Inserts a strong copy of the handle into the owner's list, appends the value, adds every shared entry under
// key 10 of the new entry's map and copies the 20-byte settings block into it.
// 0x000000014096B810
Entry_14096B810* Builder_14096B810::sub_000000014096B810(void* pPosition, Handle_14090FB40 tHandle)
{
    Owner_1409698A0* pList = pOwner;
    Body_1409698A0* pBody = sub_00000001409698A0(pList, pPosition, tHandle);
    void* pValue = *ppValue;
    Entry_14096B810* pEntry = (Entry_14096B810*)sub_0000000140969800((Owner_140969800*)pBody, pValue);
    int nKey = 10;
    AddAll_14096B810(sub_00000001409790C0(pEntry->tMap, &nKey), pShared->pData, pShared->pData + pShared->nCount);
    pEntry->tSettings = *pSettings;
    return pEntry;
}
