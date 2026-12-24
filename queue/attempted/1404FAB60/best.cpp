// iblis: std:c++17
// 0x00000001404FAB60  while the owner accepts the object, push each of its ids to the current list and advance
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier, _InterlockedExchangeAdd, _InterlockedCompareExchange, _InterlockedExchange8, _InterlockedExchange)

class RefCount_00000001407D5F40
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    bool IncrefNz()
    {
        _ReadWriteBarrier();                // an atomic load
        long nCount = nUses;
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};

// A shared reference to a resource; a copy is taken only while the resource is still alive.
struct Handle_1404D62D0
{
    void* pObject;                          // 0x00
    RefCount_00000001407D5F40* pRefCount;   // 0x08

    Handle_1404D62D0(const Handle_1404D62D0& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    __forceinline ~Handle_1404D62D0()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_00000001407D5F40* pCount = pRefCount;
            pCount->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
};

struct Object_1404FAB60
{
    char pad00[0x10];
    int* pIds;                              // 0x10
    unsigned long long nIds;                // 0x18
};


struct List_1407B9290;
List_1407B9290* sub_000000014066B4D0();   // 0x000000014066B4D0
void sub_00000001407B9290(List_1407B9290* pList, int nId);   // 0x00000001407B9290

struct Owner_1404FAB60
{
    bool sub_00000001404EE240(Handle_1404D62D0 tObject);   // 0x00000001404EE240
    void sub_00000001404EB590();   // 0x00000001404EB590
    void sub_00000001404FAB60(Handle_1404D62D0 tObject);
};

// 0x00000001404FAB60
void Owner_1404FAB60::sub_00000001404FAB60(Handle_1404D62D0 tObject)
{
    if (sub_00000001404EE240(tObject))
    {
        do
        {
            List_1407B9290* pList = sub_000000014066B4D0();
            Object_1404FAB60* pObject = (Object_1404FAB60*)tObject.pObject;
            for (int* p = pObject->pIds, *pEnd = p + pObject->nIds; p != pEnd; ++p)
                sub_00000001407B9290(pList, *p);
            sub_00000001404EB590();
        } while (sub_00000001404EE240(tObject));
    }
}
