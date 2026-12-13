extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
void sub_0000000141449030(char* pThis);   // 0x0000000141449030
struct RefCount141449190
{
    virtual void Destroy();
    virtual void DeleteThis();
    long nUses;
    long nWeaks;
};

// Destructor entered through the secondary base at +0x98: the primary part, then the shared owner at -0xA0 is released.
// 0x0000000141449190
void sub_0000000141449190(char* pThis)
{
    sub_0000000141449030(pThis - 0x98);
    RefCount141449190* pRef = *(RefCount141449190**)(pThis - 0xA0);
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
