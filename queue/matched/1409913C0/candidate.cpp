extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_140991170
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedPtr_1409913C0
{
    void* pObject;                          // 0x00
    RefCount_140991170* pRep;               // 0x08

    __forceinline void Reset()
    {
        RefCount_140991170* pOld = pRep;
        pObject = 0;
        pRep = 0;
        if (pOld && _InterlockedExchangeAdd(&pOld->nUses, -1) == 1)
        {
            pOld->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pOld->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pOld->DeleteThis();
        }
    }
};

struct Object_14088B570;
void sub_000000014088B570(void* pUnused, Object_14088B570* pObject);   // 0x000000014088B570
struct Obj_140991170;
struct Source_140991170;
void sub_0000000140991170(Obj_140991170* pThis, Source_140991170* pSource);   // 0x0000000140991170
struct Object_140991260;
struct Context_140991260;
void sub_0000000140991260(Object_140991260* pThis, Context_140991260* pContext);   // 0x0000000140991260

struct Object_1409913C0
{
    char pad000[0x10];
    SharedPtr_1409913C0 t10;                // 0x10
    SharedPtr_1409913C0 t20;                // 0x20
    SharedPtr_1409913C0 t30;                // 0x30
    SharedPtr_1409913C0 t40;                // 0x40
    char pad050[0x4C0 - 0x50];
    Object_14088B570* pOwned;               // 0x4C0
};

// Lets go of everything the object holds: the owned object, the handles, the targets and the four shared objects.
// 0x00000001409913C0
void sub_00000001409913C0(Object_1409913C0* pThis, Source_140991170* pSource)
{
    Object_14088B570* const pOld = pThis->pOwned;
    pThis->pOwned = nullptr;
    if (pOld)
        sub_000000014088B570(pThis, pOld);
    sub_0000000140991170((Obj_140991170*)pThis, pSource);
    sub_0000000140991260((Object_140991260*)pThis, (Context_140991260*)pSource);
    pThis->t40.Reset();
    pThis->t30.Reset();
    pThis->t20.Reset();
    pThis->t10.Reset();
}
