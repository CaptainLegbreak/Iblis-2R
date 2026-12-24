// 0x00000001409043A0  inserts a strong copy of a handle into the owner's list, appends this builder's value to the
// new entry and copies its 11-byte settings block into it.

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

struct Element;
Element* sub_00000001408F6B30(Element* pOwner, void* pValue);   // 0x00000001408F6B30

struct Settings_1409043A0
{
    unsigned char aBytes[11];
};

struct Entry_1409043A0
{
    char aPad0[0x114];
    Settings_1409043A0 tSettings;   // 0x114
};

struct Builder_1409043A0
{
    Owner_1408F6BD0* pOwner;            // 0x00
    Settings_1409043A0* pSettings;      // 0x08
    void* pValue;                       // 0x10

    void Insert(void* pPosition, Handle_14089E520 tHandle);
};

// 0x00000001409043A0
void Builder_1409043A0::Insert(void* pPosition, Handle_14089E520 tHandle)
{
    Owner_1408F6BD0* pList = pOwner;
    Body_1408F6BD0* pBody = sub_00000001408F6BD0(pList, pPosition, tHandle);
    Entry_1409043A0* pEntry = (Entry_1409043A0*)sub_00000001408F6B30((Element*)pBody, pValue);
    pEntry->tSettings = *pSettings;
}
