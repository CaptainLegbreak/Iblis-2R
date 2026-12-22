extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_140FC3560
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
struct Ref_140FC3560
{
    Shared_140FC3560* p;                       // 0x00

    __forceinline static void Delete(Shared_140FC3560* pShared)
    {
        pShared->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pShared, 0);
        else
            sub_00000001407E3030(pShared, 0);
    }
    __forceinline Ref_140FC3560() : p(nullptr) {}
    __forceinline Ref_140FC3560(const Ref_140FC3560& tOther) : p(tOther.p)
    {
        if (p)
            _InterlockedIncrement(&p->nRefs);
    }
    __forceinline ~Ref_140FC3560()
    {
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
            Delete(p);
    }
};

struct Floats_14107A750
{
    float* pData;                               // 0x00
    unsigned int nCount;                        // 0x08
};
struct Pairs_140FC3560
{
    float* pData;                               // 0x00
    unsigned int nCount;                        // 0x08
    unsigned int n0C;                           // 0x0C
};
struct Random_14107A750
{
    void Fill(unsigned int nMethod, const Floats_14107A750& tOut, unsigned int nOffset, unsigned int nCount);   // 0x000000014107A750
};

struct Device_140FC3560
{
    char pad00[0x1C8];
    Ref_140FC3560 tShared;                      // 0x1C8
};
struct Sampler_140FC3560
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual bool Fill(const Pairs_140FC3560& tOut, unsigned int nFirst, unsigned int nSecond, Random_14107A750* pRandom);
};
struct Context_140FC3560
{
    virtual void Slot0();
    virtual Sampler_140FC3560* GetSampler();
    char pad08[0x18];
    Device_140FC3560* pDevice;                  // 0x20

    __forceinline Ref_140FC3560 GetShared() const
    {
        if (pDevice)
            return pDevice->tShared;
        return Ref_140FC3560();
    }
};

// Fills the pairs with random numbers: through the context's own sampler, or else directly from the generator.
// 0x0000000140FC3560
void sub_0000000140FC3560(const Pairs_140FC3560* pOut, Context_140FC3560* pContext, unsigned int nFirst, unsigned int nSecond, Random_14107A750* pRandom)
{
    const Ref_140FC3560 tShared(pContext->GetShared());
    Sampler_140FC3560* pSampler = pContext->GetSampler();
    unsigned int nCount = pOut->nCount;
    if (!pSampler || !pSampler->Fill(Pairs_140FC3560{ pOut->pData, nCount, pOut->n0C }, nFirst, nSecond, pRandom))
        pRandom->Fill(2, Floats_14107A750{ pOut->pData, nCount * 2 }, 0, nCount);
}
