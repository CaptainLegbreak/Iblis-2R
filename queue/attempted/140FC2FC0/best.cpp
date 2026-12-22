extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

typedef void (*Free_00000001407EC470)(void* pMemory, int nFlags);
extern Free_00000001407EC470 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void Free_140FC2FC0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Shared_140FC2FC0
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};
struct Ref_140FC2FC0
{
    Shared_140FC2FC0* p;
    Ref_140FC2FC0() : p(nullptr) {}
    Ref_140FC2FC0(Shared_140FC2FC0* q) : p(q)
    {
        if (p)
            _InterlockedIncrement(&p->nRefs);
    }
    Ref_140FC2FC0& operator=(const Ref_140FC2FC0& o)
    {
        Shared_140FC2FC0* q = o.p;
        if (q)
            _InterlockedIncrement(&q->nRefs);
        Release();
        p = q;
        return *this;
    }
    void Release()
    {
        Shared_140FC2FC0* pShared = p;
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            Free_140FC2FC0(pShared);
        }
    }
    ~Ref_140FC2FC0() { Release(); }
};

struct Stream_140FC2FC0
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

struct Vec2_140FC2FC0
{
    float x;
    float y;
};

struct IConverter_140FC2FC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual bool Convert(Stream_140FC2FC0* pDst, Stream_140FC2FC0* pSrc, int nFormat, int nFlags);
};

struct Owner_140FC2FC0
{
    char unk000[0x1C8];
    Shared_140FC2FC0* pShared;              // 0x1C8
};

struct Source_140FC2FC0
{
    virtual void Slot0();
    virtual IConverter_140FC2FC0* GetConverter();
    char unk008[0x18];
    Owner_140FC2FC0* pOwner;                // 0x20
};

// 0x0000000140FC2FC0
void sub_0000000140FC2FC0(Stream_140FC2FC0* pDst, Source_140FC2FC0* pSource, Stream_140FC2FC0* pSrc, int nFormat, int nFlags)
{
    Ref_140FC2FC0 tRef;
    Owner_140FC2FC0* pOwner = pSource->pOwner;
    if (pOwner)
        tRef = Ref_140FC2FC0(pOwner->pShared);
    IConverter_140FC2FC0* pConverter = pSource->GetConverter();
    unsigned int nCount = pDst->nCount;
    if (pConverter)
    {
        Stream_140FC2FC0 tDst = { pDst->pData, nCount, pDst->nStride };
        Stream_140FC2FC0 tSrc = { pSrc->pData, nCount, pSrc->nStride };
        if (pConverter->Convert(&tDst, &tSrc, nFormat, nFlags))
            return;
    }
    const char* pFrom = (const char*)pSrc->pData;
    unsigned int nFromStride = pSrc->nStride;
    char* pTo = (char*)pDst->pData;
    unsigned int nToStride = pDst->nStride;
    if (pFrom && nCount && pTo)
    {
        if (nFromStride == nToStride && nToStride == 8)
        {
            memcpy(pTo, pFrom, nCount * 8);
        }
        else
        {
            for (unsigned int i = 0; i < nCount; ++i)
                *(Vec2_140FC2FC0*)(pTo + nToStride * i) = *(const Vec2_140FC2FC0*)(pFrom + nFromStride * i);
        }
    }
}
