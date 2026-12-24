// Takes a counted copy of the object's handle (pointer, shared block, int) and passes it with the moved-in pair to
// sub_00000001404E7DE0, then drops the copy (destroying the shared block on its last reference).
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Counted_14052D060
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Destroy() = 0;            // 0x18
    int nUnk08;                            // 0x08
    long volatile nRefCount;               // 0x0C
};

struct Handle_14052D060
{
    void* pValue;                          // 0x00
    Counted_14052D060* pCounted;           // 0x08
    int nValue;                            // 0x10

    Handle_14052D060(const Handle_14052D060& tOther) : pValue(tOther.pValue), pCounted(tOther.pCounted)
    {
        if (pCounted)
            _InterlockedExchangeAdd(&pCounted->nRefCount, 1);
        nValue = tOther.nValue;
    }
    ~Handle_14052D060()
    {
        if (pCounted && _InterlockedExchangeAdd(&pCounted->nRefCount, -1) == 1)
            pCounted->Destroy();
    }
};

struct Pair_14052D060
{
    void* p0;                              // 0x00
    void* p8;                              // 0x08

    Pair_14052D060(Pair_14052D060&& tOther) : p0(tOther.p0), p8(tOther.p8)
    {
        tOther.p0 = nullptr;
        tOther.p8 = nullptr;
    }
    ~Pair_14052D060();
};

struct Object_14052D060
{
    void* pVtbl;                           // 0x00
    Handle_14052D060 tHandle;              // 0x08
};

// noalias: the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) void sub_00000001404E7DE0(Handle_14052D060* pHandle, Pair_14052D060 tPair);   // 0x00000001404E7DE0

// 0x000000014052D060
void sub_000000014052D060(Object_14052D060* pObject, Pair_14052D060&& tPair)
{
    Handle_14052D060 tHandle = pObject->tHandle;
    sub_00000001404E7DE0(&tHandle, static_cast<Pair_14052D060&&>(tPair));
}
