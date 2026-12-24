// 0x000000014076CF80  copy a description into another: its fields, its four parts and its data buffer
#include <string.h>

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Pair_14076CF80
{
    unsigned long long a;
    unsigned long long b;
};

struct Desc_14076CF80
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    unsigned long long q08;                 // 0x08
    unsigned long long q10;                 // 0x10
    unsigned long long q18;                 // 0x18
    unsigned long long q20;                 // 0x20
    void* aParts[4];                        // 0x28
    void* pData;                            // 0x48
    unsigned long long nDataSize;           // 0x50
    unsigned char b58;                      // 0x58
    char pad59[7];
    Pair_14076CF80 t60;                     // 0x60

    int sub_000000014076CF80(Desc_14076CF80* pTo) const;
};

int sub_000000014076CEC0(const Desc_14076CF80* pFrom, int nOffset, Desc_14076CF80* pTo);   // 0x000000014076CEC0

// 0x000000014076CF80
int Desc_14076CF80::sub_000000014076CF80(Desc_14076CF80* pTo) const
{
    const Desc_14076CF80* pFrom = this;
    if (pTo == pFrom)
        return 0;
    pTo->n00 = pFrom->n00;
    pTo->n04 = pFrom->n04;
    pTo->q10 = pFrom->q10;
    pTo->q18 = pFrom->q18;
    pTo->q20 = pFrom->q20;
    pTo->q08 = pFrom->q08;
    pTo->b58 = pFrom->b58;
    pTo->t60 = pFrom->t60;
    int nResult = sub_000000014076CEC0(pFrom, 0x28, pTo);
    if (nResult)
        return nResult;
    nResult = sub_000000014076CEC0(pFrom, 0x30, pTo);
    if (nResult)
        return nResult;
    nResult = sub_000000014076CEC0(pFrom, 0x38, pTo);
    if (nResult)
        return nResult;
    nResult = sub_000000014076CEC0(pFrom, 0x40, pTo);
    if (nResult)
        return nResult;
    unsigned long long nSize = pFrom->nDataSize;
    if (!nSize)
        return 0;
    if (!pFrom->pData || pTo->pData || pTo->nDataSize)
        return -1;
    if (nSize > 0x80000000)
    {
        pTo->pData = nullptr;
        return -1;
    }
    pTo->pData = GetAllocator()->Allocate(nSize, 0x10);
    if (!pTo->pData)
        return -1;
    memcpy(pTo->pData, pFrom->pData, pFrom->nDataSize);
    pTo->nDataSize = pFrom->nDataSize;
    return 0;
}
