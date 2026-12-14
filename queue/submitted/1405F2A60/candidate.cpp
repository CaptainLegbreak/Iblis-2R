extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_1405F2A60
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();                 // 0x10
    virtual void DeleteThis();              // 0x18
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
};

extern void* g_0000000141E16BB8;               // 0x0000000141E16BB8
extern RefCount_1405F2A60* g_0000000141E16BC0;   // 0x0000000141E16BC0
void sub_00000001408E5FE0(void* pValue);   // 0x00000001408E5FE0

// When the shared object at 0x141E16BB8 is set: calls 0x1408E5FE0 with null, clears the pointer and its reference
// count at 0x141E16BC0, and drops that reference.
// 0x00000001405F2A60
void sub_00000001405F2A60()
{
    if (g_0000000141E16BB8)
    {
        sub_00000001408E5FE0(nullptr);
        RefCount_1405F2A60* pRep = g_0000000141E16BC0;
        g_0000000141E16BB8 = nullptr;
        g_0000000141E16BC0 = nullptr;
        if (pRep)
        {
            if (_InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
            {
                pRep->Destroy();
                long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
                if (nWeaks - 1 == 0)
                    pRep->DeleteThis();
            }
        }
    }
}
