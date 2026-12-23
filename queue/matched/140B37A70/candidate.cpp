struct RefCounted_140B37A70
{
    virtual void Slot0();
    virtual void Destroy();
    volatile long nRefs;                    // 0x08
};

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct ThreadLock_140B2C8B0;
ThreadLock_140B2C8B0* sub_0000000140B2C8B0(ThreadLock_140B2C8B0* pLock);   // 0x0000000140B2C8B0
void sub_0000000140B37AE0(RefCounted_140B37A70* pObject);   // 0x0000000140B37AE0

struct Ref_140B37A70
{
    RefCounted_140B37A70* p;
    Ref_140B37A70(RefCounted_140B37A70* pObject) : p(pObject)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nRefs, 1);
    }
    ~Ref_140B37A70()
    {
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
            p->Destroy();
    }
};

// Holds a reference on the object while it is unlinked, clears the slot the list returned, then drops the
// reference (destroying the object when it was the last).
// 0x0000000140B37A70
void sub_0000000140B37A70(RefCounted_140B37A70* pObject)
{
    void** pSlot = ((void**)sub_0000000140B2C8B0((ThreadLock_140B2C8B0*)((char*)pObject + 0x38)));
    Ref_140B37A70 ref(pObject);
    [&]() -> void
    {
        sub_0000000140B37AE0(ref.p);
        if (pSlot)
            *pSlot = 0;
    }();
}
