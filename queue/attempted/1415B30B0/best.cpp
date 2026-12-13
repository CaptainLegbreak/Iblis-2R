extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedDecrement)

struct RefCount_00000001415B30B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;               // 0x08
    long volatile nWeaks;              // 0x0C
};

extern RefCount_00000001415B30B0* g_0000000141E15440;   // 0x0000000141E15440

// Releases a global shared pointer's reference at exit.
// 0x00000001415B30B0
void sub_00000001415B30B0()
{
    RefCount_00000001415B30B0* pRep = g_0000000141E15440;
    if (pRep && _InterlockedDecrement(&pRep->nUses) == 0)
    {
        pRep->Destroy();
        if (_InterlockedDecrement(&pRep->nWeaks) == 0)
            pRep->DeleteThis();
    }
}
