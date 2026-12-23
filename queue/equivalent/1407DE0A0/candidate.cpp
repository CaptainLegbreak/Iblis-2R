// 0x00000001407DE0A0  copy a description into another: its fields, its four parts and its data buffer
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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Pair_1407DE0A0
{
    unsigned long long a;
    unsigned long long b;
};

struct Desc_1407DE0A0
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
    Pair_1407DE0A0 t60;                     // 0x60

    int sub_00000001407DE0A0(Desc_1407DE0A0* pTo) const;
};

int sub_00000001407DDFE0(const Desc_1407DE0A0* pFrom, int nOffset, Desc_1407DE0A0* pTo);   // 0x00000001407DDFE0

// 0x00000001407DE0A0
int Desc_1407DE0A0::sub_00000001407DE0A0(Desc_1407DE0A0* pTo) const
{
    const Desc_1407DE0A0* pFrom = this;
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
    int nResult = sub_00000001407DDFE0(pFrom, 0x28, pTo);
    if (nResult)
        return nResult;
    nResult = sub_00000001407DDFE0(pFrom, 0x30, pTo);
    if (nResult)
        return nResult;
    nResult = sub_00000001407DDFE0(pFrom, 0x38, pTo);
    if (nResult)
        return nResult;
    nResult = sub_00000001407DDFE0(pFrom, 0x40, pTo);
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
