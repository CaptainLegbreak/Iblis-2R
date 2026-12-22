#include <intrin.h>

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_140FC5230
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                        // 0x08
};

// A counted reference: the last one destroys the object and frees it through the installed free hook, or the default free.
struct Ref_140FC5230
{
    Shared_140FC5230* pShared;

    Ref_140FC5230() : pShared(nullptr) {}
    Ref_140FC5230(Shared_140FC5230* p) : pShared(p) { if (pShared) _InterlockedIncrement(&pShared->nRefs); }
    Ref_140FC5230(const Ref_140FC5230& tOther) : pShared(tOther.pShared) { if (pShared) _InterlockedIncrement(&pShared->nRefs); }
    Ref_140FC5230& operator=(const Ref_140FC5230& tOther) { Set(tOther); return *this; }
    void Set(const Ref_140FC5230& tOther)
    {
        if (tOther.pShared)
            _InterlockedIncrement(&tOther.pShared->nRefs);
        Drop();
        pShared = tOther.pShared;
    }
    ~Ref_140FC5230() { Drop(); }
    Shared_140FC5230* Get() const { return pShared; }
    const Ref_140FC5230* Self() const { return this; }
    void Drop()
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

struct Floats_14107A750
{
    float* pData;                               // 0x00
    unsigned int nCount;                        // 0x08
};

struct Random_14107A750
{
    void Fill(unsigned int nMethod, const Floats_14107A750& tOut, unsigned int nOffset, unsigned int nCount);   // 0x000000014107A750
};

struct Points_140FC5230
{
    float* pData;                               // 0x00
    unsigned int nCount;                        // 0x08
    unsigned int nStride;                       // 0x0C
};

// What a shape samples itself with; the ninth method returns false when it cannot.
struct Sampler_140FC5230;
struct SamplerVtbl_140FC5230
{
    void* apSlots[8];
    bool (*pfnSample)(Sampler_140FC5230* pThis, const Points_140FC5230& tPoints, void* pArg, int nFirst, int nSecond, Random_14107A750* pRandom);
};
struct Sampler_140FC5230
{
    SamplerVtbl_140FC5230* pVtbl;               // 0x00
};

struct Scene_140FC5230
{
    char aUnk000[0x1C8];
    Ref_140FC5230 tLock;                        // 0x1C8
    Ref_140FC5230 GetLock() const { return tLock; }
};

struct Shape_140FC5230
{
    virtual void Slot0();
    virtual Sampler_140FC5230* GetSampler();
    char aUnk08[0x18];
    Scene_140FC5230* pScene;                    // 0x20
    void GetLock2(Ref_140FC5230& t) const { t = pScene ? pScene->tLock : Ref_140FC5230(); }
    Ref_140FC5230 GetLock() const { return pScene ? pScene->tLock : Ref_140FC5230(); }
};

inline Shared_140FC5230* ByValue(Ref_140FC5230 t) { return t.pShared; }
inline void GetInto(const Shape_140FC5230* p, Shared_140FC5230** pp) { *pp = p->GetLock().pShared; }
struct Holder_140FC5230 { Ref_140FC5230 t; Holder_140FC5230(const Shape_140FC5230* p) : t(p->GetLock().pShared) {} };
struct Holder2_140FC5230 { Ref_140FC5230 t; Holder2_140FC5230(const Ref_140FC5230& p) : t(p) {} };
struct Holder3_140FC5230 { Ref_140FC5230 t; Holder3_140FC5230(Ref_140FC5230 p) : t(p) {} };
struct Holder4_140FC5230 { const Shape_140FC5230& r; Ref_140FC5230 t; Holder4_140FC5230(const Shape_140FC5230& p) : r(p), t(p.GetLock()) {} };

// Fills the points from the shape's own sampler, or with plain random numbers when it has none, while holding the scene's
// lock object.
// 0x0000000140FC5230
void sub_0000000140FC5230(const Points_140FC5230* pPoints, Shape_140FC5230* pShape, void* pArg, int nFirst, int nSecond, Random_14107A750* pRandom)
{
    Ref_140FC5230 tHeld(pShape->GetLock());
    Sampler_140FC5230* pSampler = pShape->GetSampler();
    unsigned int nCount = pPoints->nCount;
    if (pSampler)
    {
        Points_140FC5230 tPoints = { pPoints->pData, nCount, pPoints->nStride };
        bool (*pfnSample)(Sampler_140FC5230*, const Points_140FC5230&, void*, int, int, Random_14107A750*) = pSampler->pVtbl->pfnSample;
        if (pfnSample(pSampler, tPoints, pArg, nFirst, nSecond, pRandom))
            return;
    }
    Floats_14107A750 tOut = { pPoints->pData, nCount * 2 };
    pRandom->Fill(2, tOut, 0, nCount);
}
