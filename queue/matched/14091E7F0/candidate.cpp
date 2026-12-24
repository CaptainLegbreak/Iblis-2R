extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_14091E5A0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedPtr_14091E7F0
{
    void* pObject;                          // 0x00
    RefCount_14091E5A0* pRep;               // 0x08

    __forceinline void Reset()
    {
        RefCount_14091E5A0* pOld = pRep;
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

struct Object_14081A170;
void sub_000000014081A170(void* pUnused, Object_14081A170* pObject);   // 0x000000014081A170
struct Obj_14091E5A0;
struct Source_14091E5A0;
void sub_000000014091E5A0(Obj_14091E5A0* pThis, Source_14091E5A0* pSource);   // 0x000000014091E5A0
struct Object_14091E690;
struct Context_14091E690;
void sub_000000014091E690(Object_14091E690* pThis, Context_14091E690* pContext);   // 0x000000014091E690

struct Object_14091E7F0
{
    char pad000[0x10];
    SharedPtr_14091E7F0 t10;                // 0x10
    SharedPtr_14091E7F0 t20;                // 0x20
    SharedPtr_14091E7F0 t30;                // 0x30
    SharedPtr_14091E7F0 t40;                // 0x40
    char pad050[0x4C0 - 0x50];
    Object_14081A170* pOwned;               // 0x4C0
};

// Lets go of everything the object holds: the owned object, the handles, the targets and the four shared objects.
// 0x000000014091E7F0
void sub_000000014091E7F0(Object_14091E7F0* pThis, Source_14091E5A0* pSource)
{
    Object_14081A170* const pOld = pThis->pOwned;
    pThis->pOwned = nullptr;
    if (pOld)
        sub_000000014081A170(pThis, pOld);
    sub_000000014091E5A0((Obj_14091E5A0*)pThis, pSource);
    sub_000000014091E690((Object_14091E690*)pThis, (Context_14091E690*)pSource);
    pThis->t40.Reset();
    pThis->t30.Reset();
    pThis->t20.Reset();
    pThis->t10.Reset();
}
