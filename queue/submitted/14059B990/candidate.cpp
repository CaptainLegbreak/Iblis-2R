// Takes a counted copy of the object's handle (pointer, shared block, int) and passes it with the moved-in pair to
// sub_0000000140556680, then drops the copy (destroying the shared block on its last reference).
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Counted_14059B990
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Destroy() = 0;            // 0x18
    int nUnk08;                            // 0x08
    long volatile nRefCount;               // 0x0C
};

struct Handle_14059B990
{
    void* pValue;                          // 0x00
    Counted_14059B990* pCounted;           // 0x08
    int nValue;                            // 0x10

    Handle_14059B990(const Handle_14059B990& tOther) : pValue(tOther.pValue), pCounted(tOther.pCounted)
    {
        if (pCounted)
            _InterlockedExchangeAdd(&pCounted->nRefCount, 1);
        nValue = tOther.nValue;
    }
    ~Handle_14059B990()
    {
        if (pCounted && _InterlockedExchangeAdd(&pCounted->nRefCount, -1) == 1)
            pCounted->Destroy();
    }
};

struct Pair_14059B990
{
    void* p0;                              // 0x00
    void* p8;                              // 0x08

    Pair_14059B990(Pair_14059B990&& tOther) : p0(tOther.p0), p8(tOther.p8)
    {
        tOther.p0 = nullptr;
        tOther.p8 = nullptr;
    }
    ~Pair_14059B990();
};

struct Object_14059B990
{
    void* pVtbl;                           // 0x00
    Handle_14059B990 tHandle;              // 0x08
};

// noalias: the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) void sub_0000000140556680(Handle_14059B990* pHandle, Pair_14059B990 tPair);   // 0x0000000140556680

// 0x000000014059B990
void sub_000000014059B990(Object_14059B990* pObject, Pair_14059B990&& tPair)
{
    Handle_14059B990 tHandle = pObject->tHandle;
    sub_0000000140556680(&tHandle, static_cast<Pair_14059B990&&>(tPair));
}
