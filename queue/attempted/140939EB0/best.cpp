// Takes and drops a reference to the shared object at +0x538; dropping the last one destroys and frees it.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;

    SharedRef_0000000140614050(const SharedRef_0000000140614050& tOther)
    {
        pShared = tOther.pShared;
        if (pShared)
            _InterlockedExchangeAdd(&pShared->nRefs, 1);
    }
    ~SharedRef_0000000140614050()
    {
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pShared, 0);
            else
                sub_00000001407E3030(pShared, 0);
        }
    }
};

struct Owner_140939EB0
{
    char pad0[0x538];
    SharedRef_0000000140614050 tShared;   // 0x538
};

// 0x0000000140939EB0
bool sub_0000000140939EB0(Owner_140939EB0* pOwner)
{
    SharedRef_0000000140614050 tRef(pOwner->tShared);
    return true;
}
