struct RefCounted_140ABDAB0
{
    virtual void Slot0();
    virtual void Destroy();
    volatile long nRefs;                    // 0x08
};

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct ThreadLock_140AB2810;
ThreadLock_140AB2810* sub_0000000140AB2810(ThreadLock_140AB2810* pLock);   // 0x0000000140AB2810
void sub_0000000140ABDB20(RefCounted_140ABDAB0* pObject);   // 0x0000000140ABDB20

struct Ref_140ABDAB0
{
    RefCounted_140ABDAB0* p;
    Ref_140ABDAB0(RefCounted_140ABDAB0* pObject) : p(pObject)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nRefs, 1);
    }
    ~Ref_140ABDAB0()
    {
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
            p->Destroy();
    }
};

// Holds a reference on the object while it is unlinked, clears the slot the list returned, then drops the
// reference (destroying the object when it was the last).
// 0x0000000140ABDAB0
void sub_0000000140ABDAB0(RefCounted_140ABDAB0* pObject)
{
    void** pSlot = ((void**)sub_0000000140AB2810((ThreadLock_140AB2810*)((char*)pObject + 0x38)));
    Ref_140ABDAB0 ref(pObject);
    [&]() -> void
    {
        sub_0000000140ABDB20(ref.p);
        if (pSlot)
            *pSlot = 0;
    }();
}
