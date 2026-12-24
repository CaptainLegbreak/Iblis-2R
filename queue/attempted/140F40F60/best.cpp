#include <intrin.h>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_140F40F60
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                        // 0x08
};

// A counted reference: the last one destroys the object and frees it through the installed free hook, or the default free.
struct Ref_140F40F60
{
    Shared_140F40F60* pShared;

    Ref_140F40F60() : pShared(nullptr) {}
    Ref_140F40F60(Shared_140F40F60* p) : pShared(p) { if (pShared) _InterlockedIncrement(&pShared->nRefs); }
    Ref_140F40F60(const Ref_140F40F60& tOther) : pShared(tOther.pShared) { if (pShared) _InterlockedIncrement(&pShared->nRefs); }
    Ref_140F40F60& operator=(const Ref_140F40F60& tOther) { Set(tOther); return *this; }
    void Set(const Ref_140F40F60& tOther)
    {
        if (tOther.pShared)
            _InterlockedIncrement(&tOther.pShared->nRefs);
        Drop();
        pShared = tOther.pShared;
    }
    ~Ref_140F40F60() { Drop(); }
    Shared_140F40F60* Get() const { return pShared; }
    const Ref_140F40F60* Self() const { return this; }
    void Drop()
    {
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

struct Floats_140FF6480
{
    float* pData;                               // 0x00
    unsigned int nCount;                        // 0x08
};

struct Random_140FF6480
{
    void Fill(unsigned int nMethod, const Floats_140FF6480& tOut, unsigned int nOffset, unsigned int nCount);   // 0x0000000140FF6480
};

struct Points_140F40F60
{
    float* pData;                               // 0x00
    unsigned int nCount;                        // 0x08
    unsigned int nStride;                       // 0x0C
};

// What a shape samples itself with; the ninth method returns false when it cannot.
struct Sampler_140F40F60;
struct SamplerVtbl_140F40F60
{
    void* apSlots[8];
    bool (*pfnSample)(Sampler_140F40F60* pThis, const Points_140F40F60& tPoints, void* pArg, int nFirst, int nSecond, Random_140FF6480* pRandom);
};
struct Sampler_140F40F60
{
    SamplerVtbl_140F40F60* pVtbl;               // 0x00
};

struct Scene_140F40F60
{
    char aUnk000[0x1C8];
    Ref_140F40F60 tLock;                        // 0x1C8
    Ref_140F40F60 GetLock() const { return tLock; }
};

struct Shape_140F40F60
{
    virtual void Slot0();
    virtual Sampler_140F40F60* GetSampler();
    char aUnk08[0x18];
    Scene_140F40F60* pScene;                    // 0x20
    void GetLock2(Ref_140F40F60& t) const { t = pScene ? pScene->tLock : Ref_140F40F60(); }
    Ref_140F40F60 GetLock() const { return pScene ? pScene->tLock : Ref_140F40F60(); }
};

inline Shared_140F40F60* ByValue(Ref_140F40F60 t) { return t.pShared; }
inline void GetInto(const Shape_140F40F60* p, Shared_140F40F60** pp) { *pp = p->GetLock().pShared; }
struct Holder_140F40F60 { Ref_140F40F60 t; Holder_140F40F60(const Shape_140F40F60* p) : t(p->GetLock().pShared) {} };
struct Holder2_140F40F60 { Ref_140F40F60 t; Holder2_140F40F60(const Ref_140F40F60& p) : t(p) {} };
struct Holder3_140F40F60 { Ref_140F40F60 t; Holder3_140F40F60(Ref_140F40F60 p) : t(p) {} };
struct Holder4_140F40F60 { const Shape_140F40F60& r; Ref_140F40F60 t; Holder4_140F40F60(const Shape_140F40F60& p) : r(p), t(p.GetLock()) {} };

// Fills the points from the shape's own sampler, or with plain random numbers when it has none, while holding the scene's
// lock object.
// 0x0000000140F40F60
void sub_0000000140F40F60(const Points_140F40F60* pPoints, Shape_140F40F60* pShape, void* pArg, int nFirst, int nSecond, Random_140FF6480* pRandom)
{
    Ref_140F40F60 tHeld(pShape->GetLock());
    Sampler_140F40F60* pSampler = pShape->GetSampler();
    unsigned int nCount = pPoints->nCount;
    if (pSampler)
    {
        Points_140F40F60 tPoints = { pPoints->pData, nCount, pPoints->nStride };
        bool (*pfnSample)(Sampler_140F40F60*, const Points_140F40F60&, void*, int, int, Random_140FF6480*) = pSampler->pVtbl->pfnSample;
        if (pfnSample(pSampler, tPoints, pArg, nFirst, nSecond, pRandom))
            return;
    }
    Floats_140FF6480 tOut = { pPoints->pData, nCount * 2 };
    pRandom->Fill(2, tOut, 0, nCount);
}
