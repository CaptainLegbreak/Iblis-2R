extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
void sub_00000001413BA9F0(char* pThis);   // 0x00000001413BA9F0
struct RefCount1413BAB50
{
    virtual void Destroy();
    virtual void DeleteThis();
    long nUses;
    long nWeaks;
};

// Destructor entered through the secondary base at +0x98: the primary part, then the shared owner at -0xA0 is released.
// 0x00000001413BAB50
void sub_00000001413BAB50(char* pThis)
{
    sub_00000001413BA9F0(pThis - 0x98);
    RefCount1413BAB50* pRef = *(RefCount1413BAB50**)(pThis - 0xA0);
    if (pRef)
    {
        if (_InterlockedExchangeAdd(&pRef->nUses, -1) == 1)
        {
            pRef->Destroy();
            if (_InterlockedExchangeAdd(&pRef->nWeaks, -1) == 1)
            {
                pRef->DeleteThis();
            }
        }
    }
}
