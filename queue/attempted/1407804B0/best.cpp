extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// A shared object whose third slot takes one argument.
struct Shared_1407804B0
{
    virtual void Destroy(int nFlags);
    virtual void Slot1();
    virtual void Apply(void* pArgument);
    long volatile nRefs;   // 0x08
};

// The source whose third slot hands out a counted reference to a shared object.
struct Source_1407804B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Find(struct Ref_1407804B0* pOut, void* pKey, void* pReserved, bool bFlag);
};

// A counted reference that drops itself when it goes away.
struct Ref_1407804B0
{
    Shared_1407804B0* pShared;

    ~Ref_1407804B0()
    {
        Shared_1407804B0* pShared = this->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pShared, 0);
        else
            sub_0000000140771F10(pShared, 0);
    }
    }
};

// Looks up the shared object for the key and applies the argument to it; false when there is none.
// 0x00000001407804B0
bool sub_00000001407804B0(Source_1407804B0* pSource, void* pKey, void* pArgument, bool bFlag)
{
    {
        Ref_1407804B0 tShared;
        pSource->Find(&tShared, pKey, 0, bFlag);
        if (tShared.pShared)
        {
            tShared.pShared->Apply(pArgument);
            return true;
        }
    }
    return false;
}
