#include <intrin.h>

typedef void (*Free_0000000140614050)(void*, int);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void** ppBlock);   // 0x00000001407E3030

struct Body_1410D9290
{
    virtual void Destroy(int bDelete);
    volatile long nRefs;                // 0x08
};

inline void Release_1410D9290(Body_1410D9290* pBody)
{
    if (_InterlockedExchangeAdd(&pBody->nRefs, -1) == 1)
    {
        pBody->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pBody, 0);
        else
            reinterpret_cast<Free_0000000140614050>(sub_00000001407E3030)(pBody, 0);
    }
    // non-original: ABI-compatible free-hook fallback cast, as in the other units of this free helper
}

struct Ref_1410D9290
{
    Body_1410D9290* p;

    ~Ref_1410D9290()
    {
        if (Body_1410D9290* pBody = p)
            Release_1410D9290(pBody);
    }

    void Reset()
    {
        if (Body_1410D9290* pBody = p)
        {
            p = nullptr;
            Release_1410D9290(pBody);
        }
    }
};

struct Owner_1410D9290
{
    char _unk0x00[0x18];
    Ref_1410D9290* pData;               // 0x18
    unsigned int nCount;                // 0x20
    char _unk0x24[0x4];
    Ref_1410D9290 tExtra;               // 0x28

    void Clear();
};

// Releases every reference in the array and the extra one.
// 0x00000001410D9290
void Owner_1410D9290::Clear()
{
    unsigned int n = nCount;
    Ref_1410D9290* pEnd = pData + n;
    for (int i = -(int)n; i < 0; ++i)
        pEnd[i].~Ref_1410D9290();
    nCount = 0;
    tExtra.Reset();
}
