// iblis: std:c++17
// 0x0000000140569570  while the owner accepts the object, push each of its ids to the current list and advance
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier, _InterlockedExchangeAdd, _InterlockedCompareExchange, _InterlockedExchange8, _InterlockedExchange)

class RefCount_0000000140847080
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
struct Handle_140544B70
{
    void* pObject;                          // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    Handle_140544B70(const Handle_140544B70& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    __forceinline ~Handle_140544B70()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_0000000140847080* pCount = pRefCount;
            pCount->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
};

struct Object_140569570
{
    char pad00[0x10];
    int* pIds;                              // 0x10
    unsigned long long nIds;                // 0x18
};


struct List_14082A3D0;
List_14082A3D0* sub_00000001406DB100();   // 0x00000001406DB100
void sub_000000014082A3D0(List_14082A3D0* pList, int nId);   // 0x000000014082A3D0

struct Owner_140569570
{
    bool sub_000000014055CB90(Handle_140544B70 tObject);   // 0x000000014055CB90
    void sub_0000000140559E30();   // 0x0000000140559E30
    void sub_0000000140569570(Handle_140544B70 tObject);
};

// 0x0000000140569570
void Owner_140569570::sub_0000000140569570(Handle_140544B70 tObject)
{
    if (sub_000000014055CB90(tObject))
    {
        do
        {
            List_14082A3D0* pList = sub_00000001406DB100();
            Object_140569570* pObject = (Object_140569570*)tObject.pObject;
            for (int* p = pObject->pIds, *pEnd = p + pObject->nIds; p != pEnd; ++p)
                sub_000000014082A3D0(pList, *p);
            sub_0000000140559E30();
        } while (sub_000000014055CB90(tObject));
    }
}
