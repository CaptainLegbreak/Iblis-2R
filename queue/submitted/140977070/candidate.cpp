// 0x0000000140977070  inserts a strong copy of a handle into the owner's list, appends this builder's value to the
// new entry and copies its 11-byte settings block into it.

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

struct Settings_140977070
{
    unsigned char aBytes[11];
};

struct Entry_140977070
{
    char aPad0[0x114];
    Settings_140977070 tSettings;   // 0x114
};

struct Builder_140977070
{
    Owner_1409698A0* pOwner;            // 0x00
    Settings_140977070* pSettings;      // 0x08
    void* pValue;                       // 0x10

    void Insert(void* pPosition, Handle_14090FB40 tHandle);
};

// 0x0000000140977070
void Builder_140977070::Insert(void* pPosition, Handle_14090FB40 tHandle)
{
    Owner_1409698A0* pList = pOwner;
    Body_1409698A0* pBody = sub_00000001409698A0(pList, pPosition, tHandle);
    Entry_140977070* pEntry = (Entry_140977070*)sub_0000000140969800((Owner_140969800*)pBody, pValue);
    pEntry->tSettings = *pSettings;
}
