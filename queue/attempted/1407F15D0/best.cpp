extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// A shared object whose third slot takes one argument.
struct Shared_1407F15D0
{
    virtual void Destroy(int nFlags);
    virtual void Slot1();
    virtual void Apply(void* pArgument);
    long volatile nRefs;   // 0x08
};

// The source whose third slot hands out a counted reference to a shared object.
struct Source_1407F15D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Find(struct Ref_1407F15D0* pOut, void* pKey, void* pReserved, bool bFlag);
};

// A counted reference that drops itself when it goes away.
struct Ref_1407F15D0
{
    Shared_1407F15D0* pShared;

    ~Ref_1407F15D0()
    {
        Shared_1407F15D0* pShared = this->pShared;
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

// Looks up the shared object for the key and applies the argument to it; false when there is none.
// 0x00000001407F15D0
bool sub_00000001407F15D0(Source_1407F15D0* pSource, void* pKey, void* pArgument, bool bFlag)
{
    {
        Ref_1407F15D0 tShared;
        pSource->Find(&tShared, pKey, 0, bFlag);
        if (tShared.pShared)
        {
            tShared.pShared->Apply(pArgument);
            return true;
        }
    }
    return false;
}
