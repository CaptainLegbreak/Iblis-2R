extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedDecrement)

struct RefCount_00000001415B6050
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;               // 0x08
    unsigned long volatile nWeaks;              // 0x0C
};

extern RefCount_00000001415B6050* g_0000000141E28F08;   // 0x0000000141E28F08

// Releases a global shared pointer's reference at exit.
// 0x00000001415B6050
void sub_00000001415B6050()
{
    RefCount_00000001415B6050* pRep = g_0000000141E28F08;
    if (pRep && _InterlockedDecrement(&pRep->nUses) == 0)
    {
        pRep->Destroy();
        if (_InterlockedDecrement((long volatile*)&pRep->nWeaks) == 0)
            pRep->DeleteThis();
    }
}
