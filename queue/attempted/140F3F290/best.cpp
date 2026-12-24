extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_140F3F290
{
    virtual void Destroy(int nFlags);           // 0x00
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Flush(int nFlags);             // 0x28
    long volatile nRefs;                        // 0x08
};

// A counted reference.
struct Ref_140F3F290
{
    Shared_140F3F290* p;                       // 0x00

    __forceinline static void Delete(Shared_140F3F290* pShared)
    {
        pShared->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pShared, 0);
        else
            sub_0000000140771F10(pShared, 0);
    }
    __forceinline Ref_140F3F290() : p(nullptr) {}
    __forceinline Ref_140F3F290(const Ref_140F3F290& tOther) : p(tOther.p)
    {
        if (p)
            _InterlockedIncrement(&p->nRefs);
    }
    __forceinline ~Ref_140F3F290()
    {
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
            Delete(p);
    }
};

struct Floats_140FF6480
{
    float* pData;                               // 0x00
    unsigned int nCount;                        // 0x08
};
struct Pairs_140F3F290
{
    float* pData;                               // 0x00
    unsigned int nCount;                        // 0x08
    unsigned int n0C;                           // 0x0C
};
struct Random_140FF6480
{
    void Fill(unsigned int nMethod, const Floats_140FF6480& tOut, unsigned int nOffset, unsigned int nCount);   // 0x0000000140FF6480
};

struct Device_140F3F290
{
    char pad00[0x1C8];
    Ref_140F3F290 tShared;                      // 0x1C8
};
struct Sampler_140F3F290
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual bool Fill(const Pairs_140F3F290& tOut, unsigned int nFirst, unsigned int nSecond, Random_140FF6480* pRandom);
};
struct Context_140F3F290
{
    virtual void Slot0();
    virtual Sampler_140F3F290* GetSampler();
    char pad08[0x18];
    Device_140F3F290* pDevice;                  // 0x20

    __forceinline Ref_140F3F290 GetShared() const
    {
        if (pDevice)
            return pDevice->tShared;
        return Ref_140F3F290();
    }
};

// Fills the pairs with random numbers: through the context's own sampler, or else directly from the generator.
// 0x0000000140F3F290
void sub_0000000140F3F290(const Pairs_140F3F290* pOut, Context_140F3F290* pContext, unsigned int nFirst, unsigned int nSecond, Random_140FF6480* pRandom)
{
    const Ref_140F3F290 tShared(pContext->GetShared());
    Sampler_140F3F290* pSampler = pContext->GetSampler();
    unsigned int nCount = pOut->nCount;
    if (!pSampler || !pSampler->Fill(Pairs_140F3F290{ pOut->pData, nCount, pOut->n0C }, nFirst, nSecond, pRandom))
        pRandom->Fill(2, Floats_140FF6480{ pOut->pData, nCount * 2 }, 0, nCount);
}
