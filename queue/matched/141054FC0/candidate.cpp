#include <atomic>
#include <intrin.h>
#include <intrin.h>

typedef void (*Free_00000001405A5060)(void*, int);
extern Free_00000001405A5060 g_0000000141CF8068; // 0x0000000141CF8068
void sub_0000000140771F10(void** ppBlock);       // 0x0000000140771F10

struct Body_141054FC0
{
    virtual void Destroy(int bDelete);
    volatile long nRefs; // 0x08
};

inline void Release_141054FC0(Body_141054FC0* pBody)
{
    if (((*(std::atomic<int>*)(&pBody->nRefs))--) == 1)
    {
        pBody->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pBody, 0);
        else
            reinterpret_cast<Free_00000001405A5060>(sub_0000000140771F10)(pBody, 0);
    }
    // non-original: ABI-compatible free-hook fallback cast, as in the other units of this free helper
}

struct Ref_141054FC0
{
    Body_141054FC0* p;

    ~Ref_141054FC0()
    {
        if (Body_141054FC0* pBody = p)
            Release_141054FC0(pBody);
    }

    void Reset()
    {
        if (Body_141054FC0* pBody = p)
        {
            p = nullptr;
            Release_141054FC0(pBody);
        }
    }
};

struct Owner_141054FC0
{
    char _unk0x00[0x18];
    Ref_141054FC0* pData; // 0x18
    unsigned int nCount;  // 0x20
    char _unk0x24[0x4];
    Ref_141054FC0 tExtra; // 0x28

    void Clear();
};

// Releases every reference in the array and the extra one.
// 0x0000000141054FC0
void Owner_141054FC0::Clear()
{
    unsigned int n = nCount;
    Ref_141054FC0* pEnd = pData + n;
    for (int i = -(int)n; i < 0; ++i)
        pEnd[i].~Ref_141054FC0();
    nCount = 0;
    tExtra.Reset();
}
